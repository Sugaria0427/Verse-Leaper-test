#include "Vector2.h"

Vector2 Vector2::getUnitVec2() const
{
    if (0 == x && 0 == y) {
        return Vector2(0, 0);
    }
    else {
        return Vector2(x / sqrt(x * x + y * y), y / sqrt(x * x + y * y));;
    }
}

void Vector2::setUnit()
{
    Vector2 unit = getUnitVec2();
    x = unit.x;
    y = unit.y;
}
