#pragma once
#include "Box.h"
#include <SDL.h>
#include <vector>

class Button :
    public Box
{
public:
    enum class Name {
        menu_Continue,
        menu_Start,
        menu_Option,
        menu_Quit,
        Null
    };
    // ctor:
    Button(int x, int y, int width, int height, Name name)
        : Box(x, y, width, height), isHover(false), name(name) {
    }
    //setters & getters
    void setName(Name name) { name = name; }
    Name get_button_name() const { return name; }
    //»æ»­
    void draw(SDL_Surface* target);
    //ÅÐ¶Ï°´Å¥
    bool isMouseOn(SDL_Event event);
    static Name checkMouseOnButtonVec(SDL_Event event, std::vector<Button*>& buttons);
private:
    bool isHover;
    Name name;
};
