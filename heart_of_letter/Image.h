#pragma once
#include<SDL.h>

class Image
{
public:
    Image(const char* filePath) {
        rw = SDL_RWFromFile(filePath, "rb");
        if (!rw) {
            SDL_Log("无法打开文件: %s\n", SDL_GetError());
        }
    } 
    SDL_Surface* getSurf();
private:
    SDL_RWops* rw;
};


