#include "Image.h"

Image::Image(SDL_Renderer* SDL_renderer, const char* filePath) : imgTexture(nullptr) {
    SDL_Surface* imgSurf = SDL_LoadBMP(filePath);
    if (NULL == imgSurf) {
        SDL_Log("SDL_LoadBMP failed: %s", SDL_GetError());
    }
    imgTexture = SDL_CreateTextureFromSurface(SDL_renderer, imgSurf);
    // Ïú»Ù
    SDL_FreeSurface(imgSurf);
}
