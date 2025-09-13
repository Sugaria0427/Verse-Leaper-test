#include <SDL.h>
#include <iostream>
#include <vector>
#include "image.h"
#include "Box.h"
#include "Button.h"
#include "SceneManager.h"

#undef main

#define WIDTH 1280
#define HEIGHT 720

SDL_Window* win;
SDL_Surface* surf;

// 开始菜单选项
enum class MenuChoice
{
    StartGame, Option, Quit, Null
};
MenuChoice isInButtonVec();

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
    SceneManager* SM = new SceneManager();

    std::vector<Button*> buttonVec = initButtonVec();    // 初始化buttonVec

    MenuChoice MC = MenuChoice::Null;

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
                //MC = isInButtonVec();
                break;

            // 键盘
            }
        }

        // 处理事件
        switch (MC) {
        case MenuChoice::StartGame:
            SM->setOption(SceneOption::Game);
            break;
        case MenuChoice::Option:
            break;
        case MenuChoice::Quit:
            break;
        case MenuChoice::Null:
            break;
        }
        MC = MenuChoice::Null;

        // 渲染

        Image* backgroundImage = new Image("MenuBackground.bmp");
        SDL_Surface* bmp_surf = backgroundImage->getSurf();
        SDL_UpperBlit(bmp_surf, NULL, surf, NULL);


        for (Button* btn : buttonVec) {
            btn->draw(surf);
        }

        // 更新窗口显示
        SDL_UpdateWindowSurface(win);
    }

    // 销毁窗口
    SDL_FreeSurface(surf);
    SDL_DestroyWindow(win);
    // 退出
    SDL_Quit();
    return 0;
}
