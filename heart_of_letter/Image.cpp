#include "Image.h"

extern Renderer* renderer;

Image::Image(const char* filePath) : imgTexture(nullptr) {
    SDL_Surface* imgSurf = SDL_LoadBMP(filePath);
    if (NULL == imgSurf) {
        SDL_Log("SDL_LoadBMP failed: %s", SDL_GetError());
    }
    imgTexture = SDL_CreateTextureFromSurface(renderer->getSDLrenderer(), imgSurf);
    // Ïú»Ù
    SDL_FreeSurface(imgSurf);
}
