#pragma once
class Box
{
public:
    // ctor:
    Box(double x, double y, double width, double height) : x(x), y(y), width(width), height(height) {}
    // ²¹³äx, y£¬Íê³ÉÉùÃ÷
    double getWidth() {
        return width;
    }

    double getHeight() {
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

    void setWidth(double width) {
        this->width = width;
    }

    void setHeight(double height) {
        this->height = height;
    }

private:
    double x;
    double y;
    double width;
    double height;
};

