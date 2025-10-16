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
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        entityBox->setCollidable(isExist_);
    }
	void setOnFloor(bool onFloor) { isOnFloor_ = onFloor; }
	bool isOnFloor() const { return isOnFloor_; }
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (entityBox) {
            return entityBox;
        }
        return nullptr;
    }
protected:
    CollisionBox* entityBox = nullptr;
    bool isOnFloor_ = false;
};

