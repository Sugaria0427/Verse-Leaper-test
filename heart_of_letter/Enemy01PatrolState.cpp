#include "Enemy01PatrolState.h"

#include "Enemy.h"

class Atlas;
extern Atlas* atlasEnemy01RunRight;
extern Atlas* atlasEnemy01RunLeft;

Enemy01PatrolState::Enemy01PatrolState(GameObject* owner) : StateNode(owner)
{
    this->patroTimer = Timer();
    this->patroTimer.setWaitTime(2000);
    this->patroTimer.setCallback(
        [this]() {
            if (this->isMoveRight) {
                this->getOwner()->setSpeedX(0.5);
                this->isMoveRight = false;
            }
            else {
                this->getOwner()->setSpeedX(-0.5);
                this->isMoveRight = true;
            }
        });
}

void Enemy01PatrolState::onEnter() {
    if (this->getOwner()->getSpeed().getX() >= 0) 
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
}

void Enemy01PatrolState::update(int delta) {
	Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    this->patroTimer.update(delta);
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
    if (enemy->getInvincible()) {
		enemy->setState("Hurt");
    }
}

void Enemy01PatrolState::onExit() {}
