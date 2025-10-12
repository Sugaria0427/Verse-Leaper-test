#pragma once
#include "GameObject.h"
class Entity :
    public GameObject
{
public:
    Entity(GameObject::Tag tag_, Animation* _animation, Box* _NpcBox, int _HP = 0, int _AD = 0);
    ~Entity() override {
        CollisionManager::instance()->deleteCollisionBox(entityBox);
    }
    // 接口
    void update(int delta) override;
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        entityBox->setCollidable(isExist_);
    }
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (entityBox) {
            return entityBox;
        }
        return nullptr;
    }
protected:
    CollisionBox* entityBox = nullptr;
};

