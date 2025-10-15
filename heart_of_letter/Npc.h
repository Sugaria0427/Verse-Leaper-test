#pragma once
#include "Entity.h"
class Npc :
    public Entity
{
public:
    Npc(GameObject::Tag _tag, Animation* _animation, Box* _NpcBox) : Entity(_tag, _animation, _NpcBox) {}
    ~Npc() override = default;

private:
    Npc(const Npc& npc);
};