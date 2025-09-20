#pragma once
#include <vector>
#include <SDL.h>
#include"Image.h"

class Atlas {
public:
    // ctor & dtor
    Atlas(SDL_Renderer * SDL_renderer, const char* path, int size);
    ~Atlas();
    // getters & setters
    int getSize() const { return size; }
    std::vector<Image*> getFrameList() { return frameList; }
    SDL_Texture* getFrame(int frameCounter);
private:
    std::vector<Image*> frameList;
    int size = 0;
};
