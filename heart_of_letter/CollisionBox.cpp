#include "CollisionBox.h"

bool CollisionBox::isAnotherCollide(CollisionBox* box)
{
    bool overlapX = (box->x < this->x && this->x < box->x + box->width) 
        || (box->x < this->x + this->width && this->x + this->width < box->x + box->width)
        || (this->x < box->x && box->x < this->x + this->width)
        || (this->x < box->x + box->width && box->x + box->width < this->x + this->width);
    bool overlapY = (box->y < this->y && this->y < box->y + box->height) 
        || (box->y < this->y + this->height && this->y + this->height < box->y + box->height)
        || (this->y < box->y && box->y < this->y + this->height)
        || (this->y < box->y + box->height && box->y + box->height < this->y + this->height);
    if (overlapX && overlapY)
    {
        return true;
    }
    return false;
}
