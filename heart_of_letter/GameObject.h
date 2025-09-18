#pragma once
#include"Drawable.h"
#include"Box.h"
#include"Atlas.h"
class GameObject :
    public Drawable
{
public:
    GameObject(Atlas* _atlas, Box* _box) :atlas(_atlas), box(_box) {}
    void draw(SDL_Renderer* SDL_renderer) override;
private:
    Atlas* atlas;
    Box* box;
};

