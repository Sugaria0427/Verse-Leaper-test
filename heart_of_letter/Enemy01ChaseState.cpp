#include "Enemy01ChaseState.h"
#include "GameObjectManager.h"
#include "Enemy.h"
#include "Player.h"

class Atlas;
extern Atlas* atlasEnemy01RunRight;
extern Atlas* atlasEnemy01RunLeft;

void Enemy01ChaseState::onEnter() {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    enemy->getChaseRange().setBoxPosition(enemy->getBoxCenterX() - enemy->getChaseRange().getWidth() / 2, 
        enemy->getBoxCenterY() - enemy->getChaseRange().getHeight() / 2);
}

void Enemy01ChaseState::update(int delta) {
    // 获取敌人和玩家对象
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    // 更新追逐范围
    enemy->getChaseRange().setBoxPosition(enemy->getBoxCenterX() - enemy->getChaseRange().getWidth() / 2,
        enemy->getBoxCenterY() - enemy->getChaseRange().getHeight() / 2);
    // 追逐玩家
    if (!enemy->getChaseRange().isPointOn(player->getBoxCenterX(), player->getBoxCenterY()))
        enemy->setState("Goback");  // 超出追逐范围，切换到回归状态
    if (player->getBoxCenterX() > enemy->getBoxCenterX())
        enemy->setSpeedX(0.2);
    else if(player->getBoxCenterX() < enemy->getBoxCenterX())
        enemy->setSpeedX(-0.2);
    else enemy->setSpeedX(0);
    // 设置动画图集
    if (this->getOwner()->getSpeed().getX() >= 0)
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunRight);
    else
        this->getOwner()->setAnimationAtlas(atlasEnemy01RunLeft);
}

void Enemy01ChaseState::onExit() {}