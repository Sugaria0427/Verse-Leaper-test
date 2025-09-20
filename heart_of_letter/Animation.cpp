#include "Animation.h"

SDL_Texture* Animation::getFrameTex(int frameCounter) {
    if (frameCounter < 13) {
        return this->atlas->getFrameList()[0]->getImgTexture();
    }
    else {
        return this->atlas->getFrameList()[1]->getImgTexture();
    }
}