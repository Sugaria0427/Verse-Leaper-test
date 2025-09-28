#pragma once
#include "Atlas.h"
#include<functional>

class Animation {
public:
    Animation(Atlas* atlas, int interval_ms) 
        : atlas(atlas), interval_ms(interval_ms), timer(0), idxFrame(0) {
    }
    
    // getters & setters
    int getSize() const { return atlas->getSize(); }
    SDL_Texture* getFrameTex();
    Atlas* getAtlas() const { return atlas; }
    void setAtlas(Atlas* atlas) {
        if (atlas != this->atlas) {
            this->atlas = atlas;
            timer = 0;
            idxFrame = 0;
        }
    }
    void setCallback(std::function<void()> callback_) {
        this->callback = callback_;
    }

    bool isLastFrame() const {
        int totalFrames = atlas->getSize();
        return idxFrame == (totalFrames - 1);
    }
    void updateIdxFrame(int delta);
private:
    Atlas* atlas;
    int timer = 0;
    int idxFrame = 0;
    int interval_ms = 0;
    std::function<void()> callback = nullptr;
};

