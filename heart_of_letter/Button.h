#pragma once
#include "Box.h"


class Button :
    public Box
{
public:
    // ctor:
    Button(int x, int y, int width, int height) : Box(x, y, width, height), is_hover(false) {}
   
    

private:
    bool is_hover;
};

