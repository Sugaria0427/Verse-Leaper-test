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

    void draw(SDL_Surface* target);     // 绘制方块
    bool isMouseOn(SDL_Event event);    //判断鼠标是否在按钮上
    static Name checkMouseOnButtonVec(SDL_Event event, std::vector<Button*>& buttons);//判断鼠标是否在按钮vector中任意按钮上
private:
    bool isHover;
    Name name;
};
