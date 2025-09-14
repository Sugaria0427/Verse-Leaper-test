#pragma once
#include<SDL.h>

class Renderer;

class Image
{
public:
    // ctor & dtor
    Image(const char* filePath);
    ~Image() {
        SDL_DestroyTexture(imgTexture);
    }
    SDL_Texture* getImgTextrue() { return imgTexture; }
private:
    SDL_Texture* imgTexture;
};


