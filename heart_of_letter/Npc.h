#pragma once
#include "GameObject.h"
class Npc :
    public GameObject
{
public:
    Npc(Animation* _animation, Box* _NpcBox);
    ~Npc() {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
    }
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void update(int delta) override;
    // »ñÈ¡Åö×²Ïä
    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
private:
    CollisionBox* collisionBox = nullptr;
};