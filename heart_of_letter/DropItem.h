#pragma once
#include "Entity.h"
#include"GameObjectManager.h"

class DropItem :
    public Entity
{
public:
    DropItem(GameObject::Tag tag, Animation* _animation, Box* _DropItemBox);
    ~DropItem() override = default;

    void update(int delta) override;
    void drop(int x, int y);
protected:
    CollisionBox* interactBox;
};

