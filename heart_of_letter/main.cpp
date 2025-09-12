#define SDL_MAIN_HANDLED
#include <SDL.h>
#include"Box.h"

#define WIDTH 1280
#define HEIGHT 720

SDL_Window* win;
SDL_Surface* surf;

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

int main() {
    // 初始化
    if (!init()) {
        return -1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        // 处理事件
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
    }

    // 销毁窗口
    SDL_FreeSurface(surf);
    SDL_DestroyWindow(win);
    // 退出
    SDL_Quit();
    return 0;
}
