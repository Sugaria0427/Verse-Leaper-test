#pragma once
#include "GameObject.h"
#include"GameObjectManager.h"

class Block :
    public GameObject
{
public:
    // ctor & dtor
    Block(GameObject::Tag _tag, Animation* _animation, Box* _Box): GameObject(_tag, _animation, _Box) {
        // 创建碰撞箱
        collisionBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Block);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Null); // 无碰撞对象，可不用写onCollide函数
        this->setExist(true);
    }
    ~Block() override {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
    }
    // getters&setters
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void update(int delta) override;
private:
    CollisionBox* collisionBox = nullptr;
};

