#pragma once
#include "GameObject.h"
class Entity :
    public GameObject
{
public:
    Entity(Animation* _animation, Box* _NpcBox, int _HP = 0, int _AD = 0);
    ~Entity() override {
        CollisionManager::instance()->deleteCollisionBox(entityBox);
    }
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        entityBox->setCollidable(isExist_);
    }
    void update(int delta) override;
    // »ñÈ¡Åö×²Ïä
    CollisionBox* getCollisionBox() {
        if (entityBox) {
            return entityBox;
        }
        return nullptr;
    }
protected:
    CollisionBox* entityBox = nullptr;
};

