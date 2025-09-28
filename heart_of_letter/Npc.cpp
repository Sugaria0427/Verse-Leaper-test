#include "Npc.h"
void Npc::update(int delta) {
    if (isExist) {
        // 下坠
        this->setSpeedY(this->getSpeed().getY() + this->getGravity().getY());  // 累加速度
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setCollidable(true);
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
        this->collisionBox->setCollidable(false);
    }
}