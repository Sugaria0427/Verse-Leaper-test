#pragma once
#include "GameObject.h"
#include"GameObjectManager.h"

extern Mix_Chunk* sound_run;
extern Mix_Chunk* sound_run_grass;
extern Mix_Chunk* sound_run_wood;

class Block :
    public GameObject
{
public:
    // ctor & dtor
    Block(GameObject::Tag _tag, Animation* _animation, Box* _Box): GameObject(_tag, _animation, _Box) {
        // ´´½¨Åö×²Ïä
        collisionBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Block);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Player);
        this->setExist(true);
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
                };
            }
        );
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
    CollisionBox* getCollisionBox() { return collisionBox; }
    void update(int delta) override;
private:
    CollisionBox* collisionBox = nullptr;
};

