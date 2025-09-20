#pragma once
#include"GameObject.h"

class Player : public GameObject
{
public:
    // ctor & dtor
    Player(Animation* _animation, Box* _playerBox) : GameObject(_animation, _playerBox) {}
};

