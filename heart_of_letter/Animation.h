#pragma once
#include "Atlas.h"

class Animation {
public:
    Animation(Atlas* atlas, int interval_ms) 
        : atlas(atlas), atlasRight(atlas), atlasLeft(atlas), atlasIdle(atlas), interval_ms(interval_ms), timer(0), idxFrame(0) {
    }
    Animation(Atlas* atlasRight, Atlas* atlasLeft, Atlas* atlasIdle, int interval_ms)
        : atlasRight(atlasRight), atlasLeft(atlasLeft), atlasIdle(atlasIdle), interval_ms(interval_ms), timer(0), idxFrame(0) {
        setIdle();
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
        else if(atlas == atlasRight) {
            atlas = atlasLeft;
        }
    }
    void updateIdxFrame(int delta);
    void setIdle() {
        if (atlas != atlasIdle) {
            atlas = atlasIdle;
            timer = 0;
            idxFrame = 0;
        }
    }
    void setRight() {
        if (atlas != atlasRight) {
            atlas = atlasRight;
            timer = 0;
            idxFrame = 0;
        }
    }
    void setLeft() {
        if (atlas != atlasLeft) {
            atlas = atlasLeft;
            timer = 0;
            idxFrame = 0;
        }
    }

private:
    Atlas* atlas;
    Atlas* atlasRight;
    Atlas* atlasLeft;
    Atlas* atlasIdle;
    int timer = 0;
    int idxFrame = 0;
    int interval_ms = 0;
};

