#include "GameObject.h"

extern Camera* camera;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    if (this->isExist_) {
        SDL_Texture* texture = animation->getFrameTexture();
        SDL_Rect* winRect = box->getWindowRect(camera);
        SDL_RendererFlip flip = animation->getAtlas()->getFlip();
        SDL_RenderCopyEx(SDL_renderer, texture, NULL, winRect, 0, NULL, flip);
		delete winRect;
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
