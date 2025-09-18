#pragma once
#include"GameObject.h"

class Player : public GameObject
{
public:
    // ctor & dtor
    Player(Atlas* _atlas, Box* _playerBox) : GameObject(_atlas, _playerBox) {}
};

