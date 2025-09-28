#include "Npc.h"
void Npc::update(int delta) {
    // 下坠
    if ((this->getBoxY() >= 720 - 230) && (this->getSpeed().getY() >= 0)) {
        this->setSpeedY(0);
        this->setBoxY(720 - 230);
    }
    else {
        this->setSpeedY(this->getSpeed().getY() + this->getGravity().getY());  // 累加速度
    }
    updatePosition();
    this->animation->updateIdxFrame(delta);
    // 碰撞箱移动
    this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
}