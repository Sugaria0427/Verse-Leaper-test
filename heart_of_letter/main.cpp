#include"mainHead.h"

int main() {
    
    MouseInput msInput = { NULL, NULL };    // 初始化鼠标坐标
    
    camera = new Camera();  // 初始化摄像机
    // 初始化
    if (!init()) {
        return -1;
    }

    SDL_Event event;
    Uint64 start, end;
    int delay;
    int delta = 0;
    // 游戏主体
    while (running) {
        start = SDL_GetTicks64();
        // 获取并处理事件
        while (SDL_PollEvent(&event)) {
            if (SDL_QUIT == event.type) {
                running = false;
            }
            sceneManager->handleEvent(event);
        }
        // 获取并处理状态
        sceneManager->handleState(msInput);

        // 更新
        sceneManager->update(delta);

        // 渲染
        renderer->draw(SDL_renderer, sceneManager->getCurrentScene());  // 渲染场景
        SDL_RenderPresent(SDL_renderer);    // 更新窗口显示
        
        // 帧率控制
        end = SDL_GetTicks64();
        delay = FT - (end - start);
        if (delay > 0){
            SDL_Delay(delay);
        }
        delta = (end - start) + (delay > 0 ? delay : 0);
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
    win = SDL_CreateWindow("heart of letter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, camera->getWidth(), camera->getHeight(), 0);
    if (NULL == win) {
        SDL_Log("CreateWindow failed: %s", SDL_GetError());
        return false;
    }
    // 创建渲染器
    SDL_renderer = SDL_CreateRenderer(win, -1, 0);
    if (NULL == SDL_renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }
    renderer = new Renderer();  // 创建renderer

    /// 创建场景
    {
        // 菜单场景
        std::vector<Button*> menuButtonVec = {
            new Button(567, 357, 159, 53, Button::Name::menu_Continue, new Image(SDL_renderer, "image\\menu_continue.bmp")),
            new Button(567, 415, 158, 55, Button::Name::menu_Start, new Image(SDL_renderer, "image\\menu_start.bmp")),
            new Button(567, 474, 158, 53, Button::Name::menu_Option, new Image(SDL_renderer, "image\\menu_option.bmp")),
            new Button(567, 532, 158, 53, Button::Name::menu_Quit, new Image(SDL_renderer, "image\\menu_quit.bmp"))
        };
        menuScene = new MenuScene(new Image(SDL_renderer, "image\\MenuBackground.bmp"), menuButtonVec);
        // 游戏场景
        {
            // 赋值图集对象
            atlasPlayerIdleRight= new Atlas(SDL_renderer, "atlas\\player_idle_%d.bmp", 4);
            atlasPlayerIdleLeft= new Atlas(SDL_renderer, "atlas\\player_idle_%d.bmp", 4, SDL_FLIP_HORIZONTAL);
            atlasPlayerRunRight = new Atlas(SDL_renderer, "atlas\\player_%d.bmp", 5);
            atlasPlayerRunLeft = new Atlas(SDL_renderer, "atlas\\player_%d.bmp", 5, SDL_FLIP_HORIZONTAL);
            atlasNpc = new Atlas(SDL_renderer, "atlas\\SuShi_%d.bmp", 2);
        }
        {
            // 按钮
            std::vector<Button*> gameButtonVec = {};
            // 角色
            std::vector<GameObject*> gameObjVec = {
                //new Player(new Animation(atlasPlayerIdleRight,100), new Box(200, 0, 220, 460), 5),
                //new Npc(new Animation(atlasNpc,300), new Box(500, 0, 230, 230))
            };
            gameScene = new GameScene(new Image(SDL_renderer, "image\\GameBackground.bmp"), gameButtonVec, gameObjVec);
        }
        // 选项场景
        std::vector<Button*> optionButtonVec = {};
        optionScene = new OptionScene(new Image(SDL_renderer, "image\\OptionBackground.bmp"), optionButtonVec);

        sceneManager = new SceneManager(menuScene); // 创建sceneManager
    }
    
    return true;
}
