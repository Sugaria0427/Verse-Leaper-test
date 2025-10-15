#include "DialogueBox.h"

extern Atlas* atlasDialogue01;

DialogueBox::DialogueBox(int x, int y, int width, int height) : Box(x, y, width, height)
{
    dialogue = new Animation(atlasDialogue01);
    dialogue->stop();   // 不自动播放，不设置callback函数
}

DialogueBox::~DialogueBox()
{
    delete dialogue;
}

void DialogueBox::draw(SDL_Renderer* SDL_renderer) {
    if (this->isExist_) {
        SDL_Texture* texture = this->dialogue->getFrameTexture();
        SDL_Rect* rect = this->getWorldRect();
        int renderResult = SDL_RenderCopy(SDL_renderer, texture, NULL, rect);
        // 创建失败
        if (renderResult != 0) {
            SDL_Log("DialogueBox::draw() SDL_RenderCopy failed: %s", SDL_GetError());
        }
    }
}

void DialogueBox::next() {
    if (this->isExist()) {
        if (dialogue->isLastFrame()) {
            // 动画结束后关闭对话框
            this->setExist(false);
            this->dialogue->reset();
        }
        else {
            this->dialogue->nextIdxFrame();
        }
    }
}
