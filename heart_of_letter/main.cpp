#include<SDL.h>
#include<iostream>
#include<vector>

#include"Renderer.h"
#include"SceneManager.h"
#include"Button.h"
#include"MouseInput.h"

#undef main

#define WIDTH 1280
#define HEIGHT 720

SDL_Window* win;
SDL_Renderer* SDL_renderer;
Renderer* renderer;
SceneManager* sceneManager;
MenuScene* menuScene;
GameScene* gameScene;
std::vector<Button*> buttonVec;

static bool init();

// 创建四个按钮存入vec中
std::vector<Button*> initButtonVec() {  // 返回类型同步修改
    std::vector<Button*> buttonVec;
    Button* continueButton = new Button(567, 357, 159, 53, Button::Name::menu_Continue, new Image(SDL_renderer, "menu_continue.bmp"));
    buttonVec.push_back(continueButton);

    Button* startButton = new Button(567, 415, 158, 55, Button::Name::menu_Start, new Image(SDL_renderer, "menu_start.bmp"));
    buttonVec.push_back(startButton);

    Button* optionButton = new Button(567, 474, 158, 53, Button::Name::menu_Option, new Image(SDL_renderer, "menu_option.bmp"));
    buttonVec.push_back(optionButton);

    Button* quitButton = new Button(567, 532, 158, 53, Button::Name::menu_Quit, new Image(SDL_renderer, "menu_quit.bmp"));
    buttonVec.push_back(quitButton);

    return buttonVec;
}

int main() {
    // 初始化
    if (!init()) {
        return -1;
    }

    buttonVec = initButtonVec();    // 初始化buttonVec

    MouseInput msInput = { NULL, NULL };    // 初始化鼠标坐标

    bool running = true;
    SDL_Event event;

    while (running) {
        // 获取状态
        SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));

        // 处理状态
        Button::updateButtonHover(msInput, buttonVec);

        sceneManager->getCurrentScene()->handleState();
        // 获取并处理事件
        while (SDL_PollEvent(&event)) {
            //sceneManager->getCurrentScene()->handleEvent();
            // 处于menuScene
            if (menuScene == sceneManager->getCurrentScene()) {
                switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                // 鼠标
                case SDL_MOUSEBUTTONDOWN:
                    break;
                case SDL_MOUSEBUTTONUP:
                    switch (Button::findHoverInVec(buttonVec)) {
                    case Button::Name::menu_Start:
                    case Button::Name::menu_Continue:
                        sceneManager->setCurrentScene(gameScene);
                        break;
                    case Button::Name::menu_Option:
                        break;
                    case Button::Name::menu_Quit:
                        break;
                    case Button::Name::Null:
                        break;
                    }
                break;
                }
            }
            // 处于gameScene
            else if (gameScene == sceneManager->getCurrentScene()) {
                switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                }
            }
        }
        // 渲染
        renderer->draw(SDL_renderer, sceneManager->getCurrentScene());  // 渲染场景
        for (Button* button : buttonVec) {  // 渲染按钮
            button->draw(SDL_renderer);
        }
        // 更新窗口显示
        SDL_RenderPresent(SDL_renderer);
        SDL_Delay(15);
    }

    // 销毁
    SDL_DestroyWindow(win);
    SDL_DestroyRenderer(SDL_renderer);
    delete renderer;
    delete sceneManager;
    delete menuScene;
    delete gameScene;
    // 退出
    SDL_Quit();
    return 0;
}


static bool init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        SDL_Log("Init failed: %s", SDL_GetError());
        return false;
    }

    // 创建窗口
    win = SDL_CreateWindow("heart of letter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (NULL == win) {
        SDL_Log("CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    SDL_renderer = SDL_CreateRenderer(win, -1, 0);
    if (NULL == SDL_renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    menuScene = new MenuScene(new Image(SDL_renderer, "MenuBackground.bmp"));
    gameScene = new GameScene(new Image(SDL_renderer, "image\\GameBackground.bmp"));
    sceneManager = new SceneManager();
    renderer = new Renderer();

    return true;
}
