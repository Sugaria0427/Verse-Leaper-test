#include "DropItem.h"

DropItem::DropItem(GameObject::Tag tag_, Animation* _animation, Box* _DropItemBox)
    : Entity(tag_, _animation, _DropItemBox)
{
    //»¥¶¯Åö×²Ïä
    interactBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->interactBox->setLayerSrc(CollisionBox::Layer::Interact);
    this->interactBox->setLayerDst(CollisionBox::Layer::Player);
    interactBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "DropItemÅö×²ÁËPlayer" << std::endl;
            boxDst->getOwner()->setAD(5);
			boxDst->getOwner()->setIsImproved(true);
        }
    );
    this->interactBox->setCollidable(true);
}

void DropItem::update(int delta) {
    if (isExist) {
        Entity::update(delta);
        this->interactBox->setBox(
            this->getBoxX(),
            this->getBoxY(),
            this->getBoxWidth(),
            this->getBoxHeight()
        );
    }
}

void DropItem::drop(int x, int y)
{
    this->setBoxX(x);
    this->setBoxY(y);
    Vector2 dropSpeed(0, -10);
    this->setSpeed(dropSpeed);
}
