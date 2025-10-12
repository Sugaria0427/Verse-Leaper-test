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
            switch (this->getTag()) {
            case GameObject::Tag::DropItem01: 
                std::cout << "DropItemÅö×²ÁËPlayer" << std::endl;
                boxDst->getOwner()->setAlcohol(true);

                break;
            case GameObject::Tag::DropItem02: 
                std::cout << "DropItemÅö×²ÁËPlayer" << std::endl;
                boxDst->getOwner()->setBow(true);
                break;
            }
			this->setIsExist(false);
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

void DropItem::setIsExist(bool isExist_)
{
	Entity::setIsExist(isExist_);
    interactBox->setCollidable(isExist_);
}