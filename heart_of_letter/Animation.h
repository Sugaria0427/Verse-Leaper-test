#pragma once
#include "Atlas.h"

class Animation {
public:
    Animation(Atlas* atlas) : atlas(atlas) {}
    // getters & setters
    int getSize() const { return atlas->getSize(); }
    SDL_Texture* getFrameTex(int frameCounter);
    Atlas* getAtlas() const { return atlas; }
private:
    Atlas* atlas;
};

