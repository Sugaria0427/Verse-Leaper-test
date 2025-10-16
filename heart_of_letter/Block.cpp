#include "Block.h"
void Block::update(int delta) {
    if (isExist_) {
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // Åö×²ÏäÒÆ¶¯
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
    }
}
