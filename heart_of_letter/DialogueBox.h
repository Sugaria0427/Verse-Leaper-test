#pragma once
#include "Box.h"
#include "Animation.h"
#include "Drawable.h"

class DialogueBox :
    public Box, public Drawable
{
public:
    DialogueBox(int x, int y, int width, int height);
    ~DialogueBox();
    // 接口
    void draw(SDL_Renderer* SDL_renderer) override;
    // getters&setters
    bool isExist() const { return isExist_; }
    void setExist(bool isExist) { isExist_ = isExist; }
    void setAtlas(Atlas* atlas) { dialogue->setAtlas(atlas); }

    void next();    // 跳转下一条对话
private:
    bool isExist_ = false;
    Animation* dialogue = nullptr;
};

