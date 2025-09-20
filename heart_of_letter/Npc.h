#pragma once
#include "GameObject.h"
class Npc :
    public GameObject
{
public:
    Npc(Animation* _animation, Box* _NpcBox) : GameObject(_animation, _NpcBox) {}
};

