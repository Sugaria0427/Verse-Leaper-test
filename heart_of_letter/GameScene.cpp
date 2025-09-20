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
        sceneManager->switchTo(SceneManager::SceneType::Menu);
        break;
    }
}

void GameScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    // 处理状态
}

void GameScene::draw(SDL_Renderer* SDL_renderer) {
    drawBackground(SDL_renderer);
    drawButtonVec(SDL_renderer);
    drawGameObj(SDL_renderer);
}

void GameScene::drawGameObj(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : this->gameObjVec) {
        GameObj->draw(SDL_renderer);
    }
}