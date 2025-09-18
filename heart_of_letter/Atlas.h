#pragma once
#include <vector>
#include <SDL.h>

class Atlas {
public:
    Atlas(SDL_Renderer* renderer, const char* path, int num);
    ~Atlas();

public:
    std::vector<SDL_Texture*> frame_list;

private:
    SDL_Renderer* renderer;
};
