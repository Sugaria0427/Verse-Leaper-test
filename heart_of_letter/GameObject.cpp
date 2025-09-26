#include "GameObject.h"

extern Camera* camera;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    SDL_Texture* texture = animation->getFrameTex();
    SDL_Rect *rect = box->getSDLrect();
    rect->x -= camera->getX();
    rect->y -= camera->getY();
    SDL_RendererFlip flip = animation->getAtlas()->getFlip();
    SDL_RenderCopyEx(SDL_renderer,texture,NULL,rect,0,NULL,flip );
}

void GameObject::update(int delta) {
    updatePosition();
    this->animation->updateIdxFrame(delta);
}

void GameObject::setSpeedUnit()
{
    this->speed.setUnit();
}

void GameObject::animationFlip()
{
    this->animation->flip();
}

void GameObject::updatePosition()
{
    box->setX(box->getX() + this->speed.getX() * 8);
    box->setY(box->getY() + this->speed.getY());
}
