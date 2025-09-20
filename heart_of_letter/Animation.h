#pragma once
#include "Atlas.h"

class Animation {
public:
    Animation(Atlas* atlas, int interval_ms) 
        : atlas(atlas), atlasRight(atlas), atlasLeft(atlas), interval_ms(interval_ms), timer(0), idxFrame(0) {
    }
    Animation(Atlas* atlasRight, Atlas* atlasLeft, int interval_ms) 
        : atlasRight(atlasRight), atlasLeft(atlasLeft), interval_ms(interval_ms), timer(0), idxFrame(0) {
        atlas = atlasRight;
    }
    // getters & setters
    int getSize() const { return atlas->getSize(); }
    SDL_Texture* getFrameTex();
    Atlas* getAtlas() const { return atlas; }
    bool isFlip() { return (atlasLeft == atlas); }
    
    void flip() { 
        if (atlas == atlasLeft) {
            atlas = atlasRight;
        }
        else {
            atlas = atlasLeft;
        }
    }
    void updateIdxFrame(int delta);
private:
    Atlas* atlas;
    Atlas* atlasRight;
    Atlas* atlasLeft;
    int timer = 0;
    int idxFrame = 0;
    int interval_ms = 0;
};

