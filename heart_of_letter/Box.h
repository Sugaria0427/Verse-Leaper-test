#pragma once
#include<SDL.h>
class Box
{
public:
    // ctor:
    Box(int x, int y, int width, int height) : x(x), y(y), width(width), height(height) {  }
    // ²¹³äx, y£¬Íê³ÉÉùÃ÷
    int getWidth() {
        return width;
    }
    int getHeight() {
        return height;
    }
    int getX() {
        return x;
    }
    int getY() {
        return y;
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
private:
    int x;
    int y;
    int width;
    int height;
};

