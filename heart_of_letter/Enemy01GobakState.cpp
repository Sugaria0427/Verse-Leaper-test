#include "Enemy01GobakState.h"
#include "Enemy.h"

class Atlas;
extern Atlas* atlasEnemy01RunRight;
extern Atlas* atlasEnemy01RunLeft;

void Enemy01GobakState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
}

void Enemy01GobakState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    if(enemy->getInitPosition().getX() < enemy->getBoxX())
        enemy->setSpeedX(-1);
    else if(enemy->getInitPosition().getX() > enemy->getBoxX())
        enemy->setSpeedX(1);
    else enemy->setState("Patrol");
    // ÇÐ»»¶¯»­Í¼¼¯
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
}

void Enemy01GobakState::onExit() {}