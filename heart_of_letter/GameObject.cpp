#include "GameObject.h"

extern int frameCounter;

void GameObject::draw(SDL_Renderer* SDL_renderer) {
    SDL_Texture* texture = atlas->getFrame(frameCounter);
    SDL_Rect* rect = box->getSDLrect();
    SDL_RenderCopy(SDL_renderer, texture, NULL, rect);
}
