#include "GameObject.h"

extern int frameCounter;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    SDL_Texture* texture = animation->getFrameTex(frameCounter);
    SDL_Rect *rect = box->getSDLrect();
    SDL_RendererFlip flip = animation->getAtlas()->getFlip();
    SDL_RenderCopyEx(SDL_renderer,texture,NULL,rect,0,NULL,flip );
}

void GameObject::update() {
    updatePosition();
}

void GameObject::updatePosition()
{
    box->setX(box->getX() + this->speed.getX() * 10);
    box->setY(box->getY() + this->speed.getY() * 10);
}
