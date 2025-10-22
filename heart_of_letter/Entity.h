#pragma once
#include "GameObject.h"
#include "StateMacine.h"
class Entity :
    public GameObject
{
public:
    Entity(GameObject::Tag tag_, Animation* _animation, Box* _NpcBox, int _HP = 0, int _AD = 0);
    Entity(const Entity& src)
        : GameObject(src)
    {
        initEntityBox();
    }
    ~Entity() override {}
    // 接口
    void update(int delta) override;
    // getters&setters
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        entityBox->setCollidable(isExist_);
    }
    StateMacine& getStateMacine() { return stateMacine; }
    void setState(std::string state) { stateMacine.switchTo(state); }
	void setOnFloor(bool onFloor) { isOnFloor_ = onFloor; }
	bool isOnFloor() const { return isOnFloor_; }
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (entityBox) {
            return entityBox;
        }
        return nullptr;
    }
    void initEntityBox();
protected:
    CollisionBox* entityBox = nullptr;
    StateMacine stateMacine;
    bool isOnFloor_ = false;
};

