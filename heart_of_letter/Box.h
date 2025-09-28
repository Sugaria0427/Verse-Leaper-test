#pragma once
#include<SDL.h>
class Box
{
public:
    // ctor:
    Box(int x, int y, int width, int height) : x(x), y(y), width(width), height(height) {  }
    // ²¹³äx, y£¬Íê³ÉÉùÃ÷
    int getWidth() const {
        return width;
    }
    int getHeight() const {
        return height;
    }
    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }
    void setBox(int x, int y, int width, int height) {
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
    }
    void setX(int x) { 
        this->x = x;
    }
    void setY(int y) {
        this->y = y;
    }
    void setWidth(int width) {
        this->width = width;
    }
    void setHeight(int height) {
        this->height = height;
    }

    SDL_Rect* getSDLrect() {
        return new SDL_Rect{ x, y, width, height };
    }
protected:
    int x;
    int y;
    int width;
    int height;
};

