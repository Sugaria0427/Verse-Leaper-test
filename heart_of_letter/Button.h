#pragma once
#include "Box.h"
class Button :
    public Box
{
public:
    // ctor:
    Button(int x, int y, double width, double height);
    
    

private:
    bool is_hover;
};

