#include "Renderer.h"

void Renderer::drawMenu()
{
    drawImage();
    drawButton();
}

void Renderer::drawImage()
{
    Image* backgroundImage = new Image("MenuBackground.bmp");
    SDL_Surface* bmp_surf = backgroundImage->getSurf();
    SDL_UpperBlit(bmp_surf, NULL, surf, NULL);
}

void Renderer::drawButton()
{
    for (Button* button : buttonVec) {
        button->draw(surf);
    }
}
