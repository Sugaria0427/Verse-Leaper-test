#include "MenuScene.h"

extern SceneManager* sceneManager;
extern Camera* camera;
extern bool running;

void MenuScene::handleEvent(SDL_Event& event)
{
    switch (event.type) {
        // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_LEFT) {
            switch (Button::findHoverInVec(this->buttonVec)) {
            case Button::Name::menu_Start:
            case Button::Name::menu_Continue:
                sceneManager->switchTo(SceneManager::SceneType::Game);
                break;
            case Button::Name::menu_Option:
                sceneManager->switchTo(SceneManager::SceneType::Option);
                break;
            case Button::Name::menu_Quit:
                running = false;
                break;
            case Button::Name::Null:
                break;
            }
        }
        break;
    }
}

void MenuScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    const Uint8* kbState = SDL_GetKeyboardState(NULL);
    // 处理状态
    Button::updateButtonHover(msInput, buttonVec);
    camera->setSpeed(Vector2(0, 0));
    if (kbState[SDL_SCANCODE_RIGHT]) {
        camera->addSpeed(Vector2(1, 0));
    }
    if (kbState[SDL_SCANCODE_LEFT]) {
        camera->addSpeed(Vector2(-1, 0));
    }
    if (kbState[SDL_SCANCODE_UP]) {
        camera->addSpeed(Vector2(0, -1));
    }
    if (kbState[SDL_SCANCODE_DOWN]) {
        camera->addSpeed(Vector2(0, 1));
    }
    camera->setSpeed(camera->getSpeed().getUnit());
}

void MenuScene::update(int delta) {
    camera->setX(camera->getX() + camera->getSpeed().getX() * 5);
    camera->setY(camera->getY() + camera->getSpeed().getY() * 5);
}
