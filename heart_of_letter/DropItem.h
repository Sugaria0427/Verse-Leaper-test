#pragma once
#include "Entity.h"
class DropItem :
    public Entity
{
public:
    DropItem(Animation* _animation, Box* _DropItemBox);
    ~DropItem() override = default;

    void update(int delta) override;
private:
    CollisionBox* interactBox;
};

