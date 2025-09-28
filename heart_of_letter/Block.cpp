#include "Block.h"
void Block::update(int delta) {
    updatePosition();
    this->animation->updateIdxFrame(delta);
    // Åö×²ÏäÒÆ¶¯
    this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
}