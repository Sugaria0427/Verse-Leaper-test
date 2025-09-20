#include "GameScene.h"

extern SceneManager* sceneManager;
extern SDL_Renderer* SDL_renderer;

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
    }
}

void GameScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    const Uint8* kbState = SDL_GetKeyboardState(NULL);
    // 处理状态
    if (kbState[SDL_SCANCODE_W] || kbState[SDL_SCANCODE_S] || kbState[SDL_SCANCODE_A] || kbState[SDL_SCANCODE_D]) {
        if (kbState[SDL_SCANCODE_W]) {
            this->gameObjVec[0]->setSpeed(0, 1); // 向上移动
        }
        if (kbState[SDL_SCANCODE_S]) {
            this->gameObjVec[0]->setSpeed(0, -1); // 向下移动
        }
        if (kbState[SDL_SCANCODE_A]) {
            this->gameObjVec[0]->setSpeed(-1, 0); // 向左移动
        }
        if (kbState[SDL_SCANCODE_D]) {
            this->gameObjVec[0]->setSpeed(1, 0); // 向右移动
        }
    }
    else {
        this->gameObjVec[0]->setSpeed(0, 0);
    }
    
    // 更新
    update();
}

void GameScene::draw(SDL_Renderer* SDL_renderer) {
    drawBackground(SDL_renderer);
    drawButtonVec(SDL_renderer);
    drawGameObj(SDL_renderer);
}

void GameScene::update() {
    for (GameObject* obj : gameObjVec) {
        obj->update();
    }
}

void GameScene::drawGameObj(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : this->gameObjVec) {
        GameObj->draw(SDL_renderer);
    }
}