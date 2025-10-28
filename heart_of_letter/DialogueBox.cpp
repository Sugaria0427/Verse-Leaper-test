#include "DialogueBox.h"
#include "GameObjFactory.h"

extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;

extern std::vector<Mix_Chunk*> dialogueVec01;
extern std::vector<Mix_Chunk*> dialogueVec02;

DialogueBox::DialogueBox(int x, int y, int width, int height) : Box(x, y, width, height)
{
    dialogueAnimation = new Animation(atlasDialogue01);
    dialogueAnimation->stop();   // 不自动播放，不设置callback函数
}

DialogueBox::~DialogueBox()
{
    delete dialogueAnimation;
}

void DialogueBox::draw(SDL_Renderer* SDL_renderer) {
    if (this->isExist_) {
        SDL_Texture* texture = this->dialogueAnimation->getFrameTexture();
        SDL_Rect* rect = this->getWorldRect();
        int renderResult = SDL_RenderCopy(SDL_renderer, texture, NULL, rect);
		delete rect;
        // 创建失败
        if (renderResult != 0) {
            SDL_Log("DialogueBox::draw() SDL_RenderCopy failed: %s", SDL_GetError());
        }
    }
}

void DialogueBox::next() {
    if (this->isExist()) {
        if (dialogueAnimation->isLastFrame()) {
            // 动画结束后关闭对话框
            this->setExist(false);
            this->dialogueAnimation->reset();
            // 停止当前音频
            Mix_HaltChannel(-1);
            // 掉落弓箭
            // 控制雾气消失
            for (GameObject* obj : GameObjManager::instance()->getVec()) {
                switch (dialogue) {
                case Dialogue::npc01:
                    if (obj->getTag() == Tag::Block_Mist01) obj->setExist(false);
                    if (!GameObjManager::instance()->getPlayer()->hasArrow() && obj->getTag() == Tag::Npc_SuShi_Old_giveArrow) {
                        DropItem* dropItem = GameObjFactory::instance()->createDropItem(Tag::DropItem_Arrow, obj->getBoxX(), obj->getBoxY());
                        dropItem->drop(obj->getBoxX(), obj->getBoxY());
                        GameObjManager::instance()->addGameObj(dropItem);
                    }
                    break;
                case Dialogue::npc02:
                    if (obj->getTag() == Tag::Block_Mist02) obj->setExist(false);
                    break;
                }
            }
        }
        else {
			// 暂停当前音频
			Mix_HaltChannel(-1);
			// 播放当前帧对应音频            
            this->dialogueAnimation->nextIdxFrame();
            this->playDialogue(this->dialogueAnimation->getIndexFrame());

        }
    }
}

void DialogueBox::playDialogue(int idx)
{
    if (idx >= 0 && idx < dialogueVec.size()) {
        Mix_PlayChannel(-1, dialogueVec[idx], 0);
    }
}

void DialogueBox::start(Dialogue dialogue)
{
    this->setExist(true);
    Mix_HaltChannel(-1);
    switch (dialogue) {
    case Dialogue::npc01:
        this->dialogue = Dialogue::npc01;
        // 播放音效
        this->setDialogueVec(dialogueVec01);
        // 展示对话
        this->setAtlas(atlasDialogue01);
        break;
    case Dialogue::npc02:
        this->dialogue = Dialogue::npc02;
        this->setDialogueVec(dialogueVec02);
        this->setAtlas(atlasDialogue02);
        break;
    }
    this->playDialogue(0);
}
