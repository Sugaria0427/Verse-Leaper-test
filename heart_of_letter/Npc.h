#pragma once
#include "Entity.h"
class Npc :
    public Entity
{
public:
    Npc(Animation* _animation, Box* _NpcBox) : Entity(_animation, _NpcBox) {}
    ~Npc() override = default;

private:

};