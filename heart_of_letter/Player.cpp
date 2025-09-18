#include "Player.h"
extern int frameCounter;

void Player::draw(SDL_Renderer* SDL_renderer) {
    SDL_RenderCopy(SDL_renderer, atlas->getFrame(frameCounter), NULL, playerBox->getSDLrect());
}