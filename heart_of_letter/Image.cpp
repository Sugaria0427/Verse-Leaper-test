#include "Image.h"

Image::Image(SDL_Renderer* SDL_renderer, const char* filePath) : imgTexture(nullptr), imgSurf(nullptr) {
    imgSurf = SDL_LoadBMP(filePath);
    if (NULL == imgSurf) {
        SDL_Log("SDL_LoadBMP failed: %s", SDL_GetError());
    }
    imgTexture = SDL_CreateTextureFromSurface(SDL_renderer, imgSurf);
}
