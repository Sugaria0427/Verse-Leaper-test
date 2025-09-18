#include"mainHead.h"

int main() {
    // 初始化
    if (!init()) {
        return -1;
    }
    
    MouseInput msInput = { NULL, NULL };    // 初始化鼠标坐标
    
    SDL_Event event;

    // 游戏主体
    while (running) {
        // 处理帧计数器
        if (frameCounter >= FR) {
            frameCounter = 0;
        }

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
        // 帧计数器自增
        frameCounter++;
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
    std::vector<GameObject*> emnuObjVec = {};
    menuScene = new MenuScene(new Image(SDL_renderer, "image\\MenuBackground.bmp"), menuButtonVec, emnuObjVec);

    std::vector<Button*> gameButtonVec = {};
    Atlas* atlasChacter1 = new Atlas(SDL_renderer, "atlas\\character_%d.bmp", 2);
    Box* playerBox1 = new Box(200, 0, 220, 460);
    Atlas* atlasChacter2 = new Atlas(SDL_renderer, "atlas\\npc_%d.bmp", 2);
    Box* playerBox2 = new Box(500, 0, 460, 460);
    std::vector<GameObject*> gameObjVec = {
        new Player(atlasChacter1, playerBox1),
        new Player(atlasChacter2, playerBox2)
    };
    gameScene = new GameScene(new Image(SDL_renderer, "image\\GameBackground.bmp"), gameButtonVec, gameObjVec);

    std::vector<Button*> optionButtonVec = {};
    std::vector<GameObject*> menuObjVec = {};
    optionScene = new OptionScene(new Image(SDL_renderer, "image\\OptionBackground.bmp"), optionButtonVec, menuObjVec);

    sceneManager = new SceneManager(menuScene);
    
    renderer = new Renderer();

    return true;
}
