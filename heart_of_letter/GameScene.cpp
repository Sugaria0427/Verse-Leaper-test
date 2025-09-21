#include "GameScene.h"

extern SceneManager* sceneManager;
extern SDL_Renderer* SDL_renderer;
#define HEIGHT 720

void GameScene::handleEvent(SDL_Event& event)
{
    switch (event.type) {
    // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_RIGHT) {
            sceneManager->switchTo(SceneManager::SceneType::Menu);
        }
        break;
    case SDL_KEYDOWN:
        if (event.key.keysym.scancode == SDL_SCANCODE_SPACE && this->gameObjVec[0]->getSpeed().getY() == 0) {
            this->gameObjVec[0]->addSpeed(0, -20);
        }
    }
}

void GameScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    const Uint8* kbState = SDL_GetKeyboardState(NULL);
    // 下坠
    for (GameObject* obj : gameObjVec) {
        if ((obj->getBoxY() >= HEIGHT - 230) && (obj->getSpeed().getY() >= 0)) {
            obj->setSpeedY(0);
            obj->setBoxY(HEIGHT - 230);
        }
        else {
            obj->setSpeedY(obj->getSpeed().getY() + obj->getGravity().getY());  // 累加速度
        }
    }
    // 处理状态
    {
        this->gameObjVec[0]->setSpeedX(0);
        if (kbState[SDL_SCANCODE_A]) {
            this->gameObjVec[0]->addSpeed(-1, 0);   // 向左移动
            this->gameObjVec[0]->animationFlip();
            if (this->gameObjVec[0]->isAnimationFlip()) {}
            else { this->gameObjVec[0]->animationFlip(); }
        }
        if (kbState[SDL_SCANCODE_D]) {
            this->gameObjVec[0]->addSpeed(1, 0);    // 向右移动
            if (!(this->gameObjVec[0]->isAnimationFlip())) {}
            else { this->gameObjVec[0]->animationFlip(); }
        }
    }
}

void GameScene::draw(SDL_Renderer* SDL_renderer) {
    drawBackground(SDL_renderer);
    drawButtonVec(SDL_renderer);
    drawGameObj(SDL_renderer);
}

void GameScene::update(int delta) {
    for (GameObject* obj : gameObjVec) {
        obj->update(delta);
    }
}

void GameScene::drawGameObj(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : this->gameObjVec) {
        GameObj->draw(SDL_renderer);
    }
}