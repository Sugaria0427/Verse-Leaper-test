#include "MenuScene.h"

extern SceneManager* sceneManager;
extern Camera* camera;
extern bool running;
extern Mix_Music* music_menuBgm;
extern Mix_Chunk* sound_button;

void MenuScene::handleEvent(SDL_Event& event)
{
    MouseInput mouseInput;
    switch (event.type) {
        // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        if (event.button.button == SDL_BUTTON_LEFT && Button::findHoverInVec(this->buttonVec) != Button::Name::Null) {
			Mix_PlayChannel(-1, sound_button, 0);
        }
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
}

void MenuScene::update(int delta) {
}

void MenuScene::onEnter(){
    Mix_ResumeMusic();
    Mix_PlayMusic(music_menuBgm, -1);
}

void MenuScene::onExit() {
    Mix_HaltMusic();
}