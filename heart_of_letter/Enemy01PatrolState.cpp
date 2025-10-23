#include "Enemy01PatrolState.h"

#include "Enemy.h"
#include "Player.h"

class Atlas;
extern Atlas* atlasEnemy01RunRight;
extern Atlas* atlasEnemy01RunLeft;

Enemy01PatrolState::Enemy01PatrolState(GameObject* owner) : StateNode(owner)
{
    this->patroTimer_ = Timer();
    this->patroTimer_.setWaitTime(2000);
    this->patroTimer_.setCallback(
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

void Enemy01PatrolState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (enemy->getInitPosition().getX() != enemy->getBoxX())
        enemy->setState("Goback");  // 如果不在初始位置，切换到回归状态
    this->patroTimer_.restart();
    this->isMoveRight_ = false;
    this->getOwner()->setSpeedX(-0.5);
    if (this->getOwner()->getSpeed().getX() >= 0) 
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
}

void Enemy01PatrolState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    if (enemy->getChaseRange().isPointOn(player->getBoxCenterX(), player->getBoxCenterY())) 
        enemy->setState("Chase");
    this->patroTimer_.update(delta);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
    if (enemy->getInvincible()) {
		enemy->setState("Hurt");
    }
}

void Enemy01PatrolState::onExit() {}
