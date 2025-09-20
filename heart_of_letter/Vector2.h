#pragma once
#include<cmath>

class Vector2
{
public:
    Vector2(double _x, double _y) : x(_x), y(_y) {}

    Vector2 operator+(const Vector2 &vec2) {
        return Vector2(this->x + vec2.x, this->y + vec2.y);
    }
    void operator+=(const Vector2 &vec2) {
        *this = (*this) + vec2;
    }
    Vector2 operator*(double num) {
        return Vector2(this->x * num, this->y * num);
    }
    // getters&setters
    double getX() const { return x; }
    double getY() const { return y; }
    Vector2 getUnitVec2() const;
    void setX(double _x) { x = _x; }
    void setY(double _y) { y = _y; }
    void setUnit();
private:
    double x;
    double y;
};

