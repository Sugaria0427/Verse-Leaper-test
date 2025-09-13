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
        : Box(x, y, width, height), is_hover(false), buttonName(name) {
    }
    //绘画
    void draw(SDL_Surface* target);
    //设置按钮名称
    void setName(Name name) { buttonName = name; }
    //获取按钮名称
    Name get_button_name() const { return buttonName; }
    //判断按钮
    Name check_button(int mouseX, int mouseY, std::vector<Button*>& buttons) const;
private:
    bool is_hover;
    Name buttonName;
};
