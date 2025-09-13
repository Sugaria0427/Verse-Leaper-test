#include<SDL.h>
#include<iostream>
#include<vector>
#include"image.h"
#include"Renderer.h"
#include"Box.h"
#include"Button.h"
#include"SceneManager.h"

#undef main

#define WIDTH 1280
#define HEIGHT 720

SDL_Window* win;
SDL_Surface* surf;
Renderer* renderer;
SceneManager* sceneManager;
std::vector<Button*> buttonVec;

// 开始菜单选项
enum class MenuChoice
{
    StartGame, Option, Quit, Null
};

Button::Name checkButtonVec(SDL_Event &event, std::vector<Button*> buttonVec);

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

    // 获取窗口相关的surface
    surf = SDL_GetWindowSurface(win);
    if (NULL == surf) {
        SDL_Log("GetWindowSurface failed: %s", SDL_GetError());
        return false;
    }


    return true;
}

// 创建四个按钮存入vec中
std::vector<Button*> initButtonVec() {
    std::vector<Button*> buttonVec;
    Button* continueButton = new Button(571, 357, 149, 46, Button::Name::menu_Continue);
    buttonVec.push_back(continueButton);

    Button* startButton = new Button(571, 418, 149, 46, Button::Name::menu_Start);
    buttonVec.push_back(startButton);

    Button* optionButton = new Button(571, 474, 149, 46, Button::Name::menu_Option);
    buttonVec.push_back(optionButton);

    Button* quitButton = new Button(571, 534, 149, 46, Button::Name::menu_Quit);
    buttonVec.push_back(quitButton);

    return buttonVec;
}


int main() {
    // 初始化
    if (!init()) {
        return -1;
    }
    sceneManager = new SceneManager();

    buttonVec = initButtonVec();    // 初始化buttonVec

    bool running = true;
    SDL_Event event;


    while (running) {
        // 获取事件
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
            
            // 鼠标
            case SDL_MOUSEMOTION:
                break;
            case SDL_MOUSEBUTTONDOWN:
                break;
            case SDL_MOUSEBUTTONUP:
                // 处于menu
                switch (checkButtonVec(event, buttonVec)) {
                case Button::Name::StartGame:
                    sceneManager->setOption(SceneManager::SceneOption::Game);
                    break;
                case Button::Name::Option:
                    sceneManager->setOption(SceneManager::SceneOption::Option);
                    break;
                case Button::Name::Quit:
                    break;
                case Button::Name::Null:
                    break;
                }
                break;

            // 键盘
            }
        }

        // 处理事件
        

        // 渲染
        renderer->drawMenu();
        //Image* backgroundImage = new Image("MenuBackground.bmp");
        //SDL_Surface* bmp_surf = backgroundImage->getSurf();
        //SDL_UpperBlit(bmp_surf, NULL, surf, NULL);

        //for (Button* btn : buttonVec) {
        //    btn->drawMenu(surf);
        //}

        // 更新窗口显示
        SDL_UpdateWindowSurface(win);
        SDL_Delay(15);
    }

    // 销毁窗口
    SDL_FreeSurface(surf);
    SDL_DestroyWindow(win);
    // 退出
    SDL_Quit();
    return 0;
}
