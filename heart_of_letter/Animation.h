#pragma once
#include "Atlas.h"

class Animation {
public:
    Animation(Atlas* atlas) : atlas(atlas) {}
    // getters & setters
    int getSize() const { return atlas->getSize(); }
    SDL_Texture* getFrameTex(int frameCounter);
private:
    Atlas* atlas;
};

