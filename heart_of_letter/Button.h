#pragma once
#include "Box.h"
#include <SDL.h>

class Button :
    public Box
{
public:
    enum class Name
    {
        StartGame,
        Option,
        Quit,
        Null
    };
    // ctor:
    Button(int x, int y, int width, int height) : Box(x, y, width, height), is_hover(false) {}
    //»æ»­
    void draw(SDL_Surface* target);

private:
    bool is_hover;
    
};