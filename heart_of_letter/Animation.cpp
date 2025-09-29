#include "Animation.h"

SDL_Texture* Animation::getFrameTex() {
    return this->atlas->getFrameList()[idxFrame]->getImgTexture();
}
void Animation::updateIdxFrame(int delta) {
    if (!isStopped) {
        timer += delta;
        if (timer >= interval_ms) {
            if (isLastFrame() && callback) {
                callback();
            }
            idxFrame = (idxFrame + 1) % atlas->getFrameList().size();
            timer = 0;
        }
    }
}

void Animation::stop(){
    if (!isStopped) {
        isStopped = true;
    }
}
