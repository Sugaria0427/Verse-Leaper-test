#include "Block.h"

Block::Block(GameObject::Tag _tag, Animation* _animation, Box* _Box)
    : GameObject(_tag, _animation, _Box) {
    initCollisionBox();
}

Block::Block(const Block& block)
    : GameObject(block) {
    initCollisionBox();
}

Block::~Block()
{
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        this->initCollisionBox();
        break;
    case Tag::Block_Mist02:
        this->initCollisionBox();
        break;
    default:
        break;
    }
}

GameObject* Block::clone() {
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        this->initCollisionBox();
        return this;
        break;
    case Tag::Block_Mist02:
        this->initCollisionBox();
        return this;
        break;
    default:
        return new Block(*this);
        break;
    }
}

void Block::beDeleted() {
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        return;
        break;
    case Tag::Block_Mist02:
        return;
        break;
    default:
        delete this;
        break;
    }
}

void Block::update(int delta) {
    if (isExist_) {
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
    }
}

void Block::initCollisionBox()
{
    // 创建碰撞箱
    collisionBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->collisionBox->setLayerSrc(CollisionBox::Layer::Block);
    this->collisionBox->setLayerDst(CollisionBox::Layer::Null); // 无碰撞对象，可不用写onCollide函数
    collisionBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            switch (this->getTag()) {
            case GameObject::Tag::Block01:
                sound_run = sound_run_grass;
                break;
            case GameObject::Tag::Block02:
                sound_run = sound_run_wood;
                break;
            case GameObject::Tag::Block03:
                sound_run = sound_run_wood;
                break;
            case GameObject::Tag::Block_Mist01:
                sound_run = nullptr;
                break;
            case GameObject::Tag::Block_Mist02:
                sound_run = nullptr;
                break;
            };
        }
    );
    if (!this->isExist()) collisionBox->setCollidable(false);
    else collisionBox->setCollidable(true);
}
