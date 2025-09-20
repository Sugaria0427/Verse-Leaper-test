#include "GameObject.h"

extern int frameCounter;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    SDL_Texture* texture = animation->getFrameTex(frameCounter);
    SDL_Rect* rect = box->getSDLrect();
    SDL_RenderCopy(SDL_renderer, texture, NULL, rect);
}

void GameObject::update() {
    updatePosition();
}

void GameObject::setSpeedUnit()
{
    this->speed.setUnit();
}

void GameObject::updatePosition()
{
    box->setX(box->getX() + this->speed.getX() * 8);
    this->speed.setY(this->speed.getY() + this->gravity.getY());
    box->setY(box->getY() + this->speed.getY() * 0.2);
}
