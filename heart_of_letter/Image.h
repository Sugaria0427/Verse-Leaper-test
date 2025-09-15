#pragma once
#include<SDL.h>

class Image
{
public:
    // ctor & dtor
    Image(SDL_Renderer* SDL_renderer, const char* filePath);
    ~Image() {
        SDL_DestroyTexture(imgTexture);
    }
    SDL_Texture* getImgTextrue() { return imgTexture; }
private:
    SDL_Texture* imgTexture;
};


