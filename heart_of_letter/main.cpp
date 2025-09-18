#include<SDL.h>
#include<iostream>
#include<vector>
#include"Renderer.h"
#include"SceneManager.h"
#include"MenuScene.h"
#include"GameScene.h"
#include"OptionScene.h"
#include"Button.h"
#include"MouseInput.h"
#include"Atlas.h"
#undef main

#define WIDTH 1280
#define HEIGHT 720
#define FR 25
#define FT 1000 / FR

SDL_Window* win;
SDL_Renderer* SDL_renderer;
Renderer* renderer;
SceneManager* sceneManager;
Scene* menuScene;
Scene* gameScene;
Scene* optionScene;
bool running = true;
Atlas* atlasChacter = nullptr;
static bool init();

int main() {
    atlasChacter = new Atlas(SDL_renderer, "character_%d.bmp", 2);
    
    // 初始化
    if (!init()) {
        return -1;
    }
    MouseInput msInput = { NULL, NULL };    // 初始化鼠标坐标
    
    SDL_Event event;

    // 游戏主体
    while (running) {
        Uint64 start, end;
        int delay;
        start = SDL_GetTicks64();

        // 获取并处理状态
        sceneManager->getCurrentScene()->handleState(msInput);
        // 获取并处理事件
        while (SDL_PollEvent(&event)) {
            if (SDL_QUIT == event.type) {
                running = false;
            }
            sceneManager->getCurrentScene()->handleEvent(event);
        }
        // 渲染
        renderer->draw(SDL_renderer, sceneManager->getCurrentScene());  // 渲染场景
        // 更新窗口显示
        SDL_RenderPresent(SDL_renderer);
        end = SDL_GetTicks64();
        delay = FT - (end - start);
        if (delay > 0){
            SDL_Delay(delay);
        }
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

    std::vector<Button*> menuButtonVec = {
        new Button(567, 357, 159, 53, Button::Name::menu_Continue, new Image(SDL_renderer, "image\\menu_continue.bmp")),
        new Button(567, 415, 158, 55, Button::Name::menu_Start, new Image(SDL_renderer, "image\\menu_start.bmp")),
        new Button(567, 474, 158, 53, Button::Name::menu_Option, new Image(SDL_renderer, "image\\menu_option.bmp")),
        new Button(567, 532, 158, 53, Button::Name::menu_Quit, new Image(SDL_renderer, "image\\menu_quit.bmp"))
    };
    menuScene = new MenuScene(new Image(SDL_renderer, "image\\MenuBackground.bmp"), menuButtonVec);
    std::vector<Button*> gameButtonVec = {};
    gameScene = new GameScene(new Image(SDL_renderer, "image\\GameBackground.bmp"), gameButtonVec);
    std::vector<Button*> optionButtonVec = {};
    optionScene = new OptionScene(new Image(SDL_renderer, "image\\OptionBackground.bmp"), optionButtonVec);
    sceneManager = new SceneManager(menuScene);
    renderer = new Renderer();

    return true;
}
