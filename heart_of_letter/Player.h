#pragma once
#include"Box.h"
#include"Atlas.h"
#include"Drawable.h"
class Player : public Drawable
{
public:
    // ctor & dtor
    Player(Atlas* _atlas, Box* _playerBox) :atlas(_atlas), playerBox(_playerBox) {}
    void draw(SDL_Renderer* SDL_renderer);
private:
    Atlas* atlas;
    Box* playerBox;
};

