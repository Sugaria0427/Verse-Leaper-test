#include "Block.h"
void Block::update(int delta) {
    if (isExist) {
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // Åö×²ÏäÒÆ¶¯
        this->collisionBox->setCollidable(true);
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
        this->collisionBox->setCollidable(false);
    }
}