#include "GameObject.h"

extern Camera* camera;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    if (this->isExist) {
        SDL_Texture* texture = animation->getFrameTex();
        SDL_Rect* rect = box->getSDLrect();
        SDL_Rect dstRect = { (rect->x - camera->getX()) * camera->getZoom(), (rect->y - camera->getY()) * camera->getZoom(), rect->w * camera->getZoom(), rect->h * camera->getZoom()};
        SDL_RendererFlip flip = animation->getAtlas()->getFlip();
        SDL_RenderCopyEx(SDL_renderer, texture, NULL, &dstRect, 0, NULL, flip);
    }
}


void GameObject::setSpeedUnit()
{
    this->speed.setUnit();
}

void GameObject::updatePosition()
{
    box->setX(box->getX() + this->speed.getX() * 8);
    box->setY(box->getY() + this->speed.getY());
}
