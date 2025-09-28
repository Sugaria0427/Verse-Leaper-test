#include "Animation.h"

SDL_Texture* Animation::getFrameTex() {
    return this->atlas->getFrameList()[idxFrame]->getImgTexture();
}
void Animation::updateIdxFrame(int delta) {
    timer += delta;
    if (timer >= interval_ms) {
        idxFrame = (idxFrame + 1) % atlas->getFrameList().size();
        if(isLastFrame() && callback){
            callback();
        }
        timer = 0;
    }
}