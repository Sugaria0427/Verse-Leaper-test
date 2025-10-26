#include "EnemyDogStates.h"
#include "GameObjFactory.h"
#include "Enemy_sub.h"

class Atlas;
extern Atlas* atlasEnemyDogRunRight;
extern Atlas* atlasEnemyDogRunLeft;
extern Atlas* atlasEnemyDogDead;

extern Mix_Chunk* sound_die;
extern Mix_Chunk* sound_dogRun;
extern Mix_Chunk* sound_dogChase;
extern Mix_Chunk* sound_dogGoback;

EnemyDogPatrolState::EnemyDogPatrolState(GameObject* owner) : StateNode(owner)
{
    this->patrolTimer_ = Timer();
    this->patrolTimer_.setWaitTime(2000);
    this->patrolTimer_.setOneShot(false);
    this->patrolTimer_.setCallback(
        [this]() {
            if (this->isMoveRight_) 
                this->getOwner()->setSpeedX(-0.5);
            else 
                this->getOwner()->setSpeedX(0.5);
            this->isMoveRight_ = !this->isMoveRight_;
        }
    );
}
void EnemyDogPatrolState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (enemy->getInitPosition().getX() != enemy->getBoxX())
        enemy->setState("Goback");  // 如果不在初始位置，切换到回归状态
    this->patrolTimer_.restart();
    this->isMoveRight_ = false;
    this->getOwner()->setSpeedX(-0.5);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAtlas(atlasEnemyDogRunRight);
    else
        this->getOwner()->setAtlas(atlasEnemyDogRunLeft);
}
void EnemyDogPatrolState::update(int delta) {
    EnemyDog* dog = dynamic_cast<EnemyDog*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    if (dog->getInvincible()) {
        dog->setState("Hurt");
        return;
    }
    else if (dog->getChaseRange().isPointOn(player->getBoxCenterX(), player->getBoxCenterY())) {
        dog->setState("Chase");
        return;
    }
    this->patrolTimer_.update(delta);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAtlas(atlasEnemyDogRunRight);
    else
        this->getOwner()->setAtlas(atlasEnemyDogRunLeft);
}
void EnemyDogPatrolState::onExit() {}

EnemyDogHurtState::EnemyDogHurtState(GameObject* owner) : StateNode(owner) {
    this->hurtTimer = new Timer();
    this->hurtTimer->setWaitTime(500);
}
void EnemyDogHurtState::onEnter() {
    this->hurtTimer->restart();
    if (GameObjManager::instance()->getPlayer()->getBoxCenterX() < this->getOwner()->getBoxCenterX()) {
        this->getOwner()->setSpeedX(1);
    }
    else {
        this->getOwner()->setSpeedX(-1);
    }
}
void EnemyDogHurtState::update(int delta) {
    this->hurtTimer->update(delta);
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (this->getOwner()->IsDead()) {
        enemy->setState("Dead");
        return;
    }
    else if (this->hurtTimer->isShotted()) {
        enemy->setState("Patrol");
        return;
    }
}
void EnemyDogHurtState::onExit() {}

EnemyDogDeadState::EnemyDogDeadState(GameObject* owner) : StateNode(owner) {}
void EnemyDogDeadState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    dieChannel = Mix_PlayChannel(-1, sound_die, 0);
    enemy->setSpeed(0, 0);
    enemy->setAtlas(atlasEnemyDogDead);
}
void EnemyDogDeadState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    DropItem* dropItem = nullptr;
    if (enemy->willDrop()) {
        switch (enemy->getTag()) {
        case Tag::Enemy_Dog:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        case Tag::Enemy_Eagle:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(Tag::DropItem_DoubleJump, enemy->getBoxX(), enemy->getBoxY());
            break;
        default:
            dropItem = GameObjFactory::instance()->createDropItem(Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        }
        dropItem->drop(enemy->getBoxX(), enemy->getBoxY());
        GameObjManager::instance()->addGameObj(dropItem);
        enemy->setWillDrop(false);
        enemy->setExist(false);
    }
}
void EnemyDogDeadState::onExit() {
    Mix_HaltChannel(dieChannel);
}

EnemyDogGobakState::EnemyDogGobakState(GameObject* owner) : StateNode(owner) {}
void EnemyDogGobakState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAtlas(atlasEnemyDogRunRight);
    else
        this->getOwner()->setAtlas(atlasEnemyDogRunLeft);
    dogGobackChannel = Mix_PlayChannel(-1, sound_dogGoback, 0);
}
void EnemyDogGobakState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (enemy->getInvincible()) {
        enemy->setState("Hurt");    // 切换到受伤状态
        return;
    }
    if (enemy->getInitPosition().getX() < enemy->getBoxX())
        enemy->setSpeedX(-1);
    else if (enemy->getInitPosition().getX() > enemy->getBoxX())
        enemy->setSpeedX(1);
    else {
        enemy->setState("Patrol");
        return;
    }
    // 切换动画图集
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAtlas(atlasEnemyDogRunRight);
    else
        this->getOwner()->setAtlas(atlasEnemyDogRunLeft);
}
void EnemyDogGobakState::onExit() {
	Mix_HaltChannel(dogGobackChannel);
}

void EnemyDogChaseState::onEnter() {
    EnemyDog* dog = dynamic_cast<EnemyDog*>(this->getOwner());
    dog->getChaseRange().setBoxPosition(dog->getBoxCenterX() - dog->getChaseRange().getWidth() / 2,
        dog->getBoxCenterY() - dog->getChaseRange().getHeight() / 2);
	dogRunChannel = Mix_PlayChannel(-1, sound_dogRun, 0);
	dogChaseChannel = Mix_PlayChannel(-1, sound_dogChase, 0);
}
void EnemyDogChaseState::update(int delta) {
    // 获取敌人和玩家对象
    EnemyDog* dog = dynamic_cast<EnemyDog*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    // 更新追逐范围
    dog->getChaseRange().setBoxPosition(dog->getBoxCenterX() - dog->getChaseRange().getWidth() / 2,
        dog->getBoxCenterY() - dog->getChaseRange().getHeight() / 2);
    if (dog->getInvincible()) {
        dog->setState("Hurt");    // 切换到受伤状态
        return;
    }
    else if (!dog->getChaseRange().isPointOn(player->getBoxCenterX(), player->getBoxCenterY())) {
        dog->setState("Goback");  // 超出追逐范围，切换到回归状态
        return;
    }
    // 追逐玩家
    if (player->getBoxCenterX() > dog->getBoxCenterX())
        dog->setSpeedX(0.2);
    else if (player->getBoxCenterX() < dog->getBoxCenterX())
        dog->setSpeedX(-0.2);
    else dog->setSpeedX(0);
    // 设置动画图集
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAtlas(atlasEnemyDogRunRight);
    else
        this->getOwner()->setAtlas(atlasEnemyDogRunLeft);
}
void EnemyDogChaseState::onExit() {
    Mix_HaltChannel(dogRunChannel);
	Mix_HaltChannel(dogChaseChannel);
}