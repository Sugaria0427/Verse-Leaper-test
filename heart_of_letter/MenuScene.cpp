#include "MenuScene.h"

extern SceneManager* sceneManager;

void MenuScene::draw(SDL_Renderer* SDL_renderer)
{

}

void MenuScene::handleEvent(SDL_Event& event)
{
    switch (event.type) {
        // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        switch (Button::findHoverInVec(this->buttonVec)) {
        case Button::Name::menu_Start:
        case Button::Name::menu_Continue:
            sceneManager->switchTo(SceneManager::SceneType::Game);
            break;
        case Button::Name::menu_Option:
            sceneManager->switchTo(SceneManager::SceneType::Option);
            break;
        case Button::Name::menu_Quit:
            break;
        case Button::Name::Null:
            break;
        }
        break;
    }
}

void MenuScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    // 处理状态
    Button::updateButtonHover(msInput, buttonVec);
}
