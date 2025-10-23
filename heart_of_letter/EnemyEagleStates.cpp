#include "EnemyEagleStates.h"
#include "GameObjFactory.h"

extern Atlas* atlasEnemyEagleFlyRight;
extern Atlas* atlasEnemyEagleFlyLeft;
extern Atlas* atlasEnemyDead;
extern Mix_Chunk* sound_die;
extern Mix_Chunk* sound_eagleFly;
extern Mix_Chunk* sound_eagleHawk;

EnemyEaglePatrolState::EnemyEaglePatrolState(GameObject* owner) : StateNode(owner)
{
    this->patrolTimer_ = Timer();
    this->patrolTimer_.setWaitTime(2000);
    this->patrolTimer_.setCallback(
        [this]() {
            if (this->isMoveRight_) {
                this->getOwner()->setSpeedX(-0.5);
                this->isMoveRight_ = false;
            }
            else {
                this->getOwner()->setSpeedX(0.5);
                this->isMoveRight_ = true;
            }
        }
    );
}
void EnemyEaglePatrolState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    this->patrolTimer_.restart();
    this->isMoveRight_ = false;
    this->getOwner()->setSpeedX(-0.5);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemyEagleFlyRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemyEagleFlyLeft);
}
void EnemyEaglePatrolState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    if (enemy->getInvincible()) {
        enemy->setState("Hurt");
        return;
    }
    this->patrolTimer_.update(delta);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemyEagleFlyRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemyEagleFlyLeft);
    if (enemy->getChaseRange().isPointOn(player->getBoxCenterX(), player->getBoxCenterY()) && player->isExist()) {
        Mix_PlayChannel(-1, sound_eagleFly, -1);
    }
}
void EnemyEaglePatrolState::onExit() {
	Mix_HaltChannel(-1);
}

EnemyEagleHurtState::EnemyEagleHurtState(GameObject* owner) : StateNode(owner) {
    this->hurtTimer = new Timer();
    this->hurtTimer->setWaitTime(500);
    this->hurtTimer->setCallback(
        [this]() {
            Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
            enemy->setState("Patrol");
        });
}
void EnemyEagleHurtState::onEnter() {
    if (GameObjManager::instance()->getPlayer()->getBoxCenterX() < this->getOwner()->getBoxCenterX()) {
        this->getOwner()->setSpeedX(1);
    }
    else {
        this->getOwner()->setSpeedX(-1);
    }
	Mix_PlayChannel(-1, sound_eagleHawk, 0);
}
void EnemyEagleHurtState::update(int delta) {
    this->hurtTimer->update(delta);
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (this->getOwner()->getIsDead()) {
        enemy->setState("Dead");
        return;
    }
}
void EnemyEagleHurtState::onExit() {
	Mix_HaltChannel(-1);
}

EnemyEagleDeadState::EnemyEagleDeadState(GameObject* owner) : StateNode(owner) {}
void EnemyEagleDeadState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    Mix_PlayChannel(-1, sound_die, 0);
    enemy->setSpeed(0, 0);
    enemy->setAnimationAtlas(atlasEnemyDead);
}
void EnemyEagleDeadState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    DropItem* dropItem = nullptr;
    if (enemy->willDrop()) {
        switch (enemy->getTag()) {
        case GameObject::Tag::Enemy_Dog:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        case GameObject::Tag::Enemy_Eagle:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_DoubleJump, enemy->getBoxX(), enemy->getBoxY());
            break;
        default:
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        }
        dropItem->drop(enemy->getBoxX(), enemy->getBoxY());
        GameObjManager::instance()->addGameObj(dropItem);
        enemy->setWillDrop(false);
        enemy->setExist(false);
    }
}
void EnemyEagleDeadState::onExit() {}
