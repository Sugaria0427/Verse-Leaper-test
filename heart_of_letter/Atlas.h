#pragma once
#include <vector>
#include <SDL.h>

class Atlas {
public:
    // ctor & dtor
    Atlas(SDL_Renderer * SDL_renderer, const char* path, int size);
    ~Atlas();
    // getters & setters
    int getSize() const { return size; }
    std::vector<SDL_Texture*> getFrameList() { return frameList; }
    SDL_Texture* getFrame(int frameCounter);
private:
    std::vector<SDL_Texture*> frameList;
    int size = 0;
};
