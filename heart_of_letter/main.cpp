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
    Mix_Quit();
    SDL_Quit();
    return 0;
}


static bool init() {
    //SDL音频库初始化
    SDL_Init(SDL_INIT_EVERYTHING);
    Mix_Init(MIX_INIT_MP3);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    Mix_AllocateChannels(32);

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
        // 音频加载
        Mix_VolumeMusic(128);
        music_menuBgm = Mix_LoadMUS("music\\BGM\\music_menuBgm.mp3");
        music_initialBgm = Mix_LoadMUS("music\\BGM\\music_initialBgm.mp3");
		music_tigerBgm = Mix_LoadMUS("music\\BGM\\music_tigerBgm.mp3");
		music_bossBgm = Mix_LoadMUS("music\\BGM\\music_bossBgm.mp3");

        sound_jump_normal = Mix_LoadWAV("music\\sound_jump.wav");
        sound_jumpPad = Mix_LoadWAV("music\\sound_jumpPad.wav");
        sound_run_grass= Mix_LoadWAV("music\\sound_run_grass.wav");
		sound_run_ice = Mix_LoadWAV("music\\sound_run_ice.wav");
		sound_run_cloud = Mix_LoadWAV("music\\sound_run_cloud.wav");
        sound_hit= Mix_LoadWAV("music\\sound_hit.wav");
		sound_button = Mix_LoadWAV("music\\sound_button.wav");
		sound_grunt = Mix_LoadWAV("music\\sound_grunt.wav");
		sound_arrow = Mix_LoadWAV("music\\sound_arrow.wav");
		sound_bell = Mix_LoadWAV("music\\sound_bell.wav");
		sound_board = Mix_LoadWAV("music\\sound_board.wav");

        sound_die = Mix_LoadWAV("music\\sound_die.wav");
		sound_dogRun = Mix_LoadWAV("music\\dog\\sound_dogRun.wav");
		sound_dogChase = Mix_LoadWAV("music\\dog\\sound_dogChase.wav");
		sound_dogGoback = Mix_LoadWAV("music\\dog\\sound_dogGoback.wav");
		sound_eagleFly = Mix_LoadWAV("music\\eagle\\sound_eagleFly.wav");
		sound_eagleHawk = Mix_LoadWAV("music\\eagle\\sound_eagleHawk.wav");
		sound_tigerAttack = Mix_LoadWAV("music\\tiger\\sound_tigerAttack.wav");
		sound_tigerRun = Mix_LoadWAV("music\\tiger\\sound_tigerRun.wav");
		sound_tigerJump = Mix_LoadWAV("music\\tiger\\sound_tigerJump.wav");
		sound_bossLasser = Mix_LoadWAV("music\\boss\\sound_bossLasser.wav");
		sound_bossMove = Mix_LoadWAV("music\\boss\\sound_bossMove.wav");
		sound_bossFire = Mix_LoadWAV("music\\boss\\sound_bossFire.wav");
		sound_bossWeak = Mix_LoadWAV("music\\boss\\sound_bossWeak.wav");
		sound_bossBarrage = Mix_LoadWAV("music\\boss\\sound_bossBarrage.wav");

        dialogueVec_giveArrow = {
            Mix_LoadWAV("dialogue\\giveArrow\\FirstSuShi01.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\giveArrow\\FirstSuShi02.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\giveArrow\\FirstSuShi03.wav")
        };
        dialogueVec_alcohol = {
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\alcohol\\SecondSuShi01.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\alcohol\\SecondSuShi02.wav"),
            Mix_LoadWAV("empty")
        };
        dialogueVec_OldMan = {
            Mix_LoadWAV("dialogue\\oldMan\\Oldman01.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\oldMan\\Oldman02.wav"),
			Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\oldMan\\Oldman03.wav")
		};
        dialogueVec_Young = {
            Mix_LoadWAV("dialogue\\young\\Taishou01.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\young\\Taishou02.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\young\\Taishou03.wav"),
            Mix_LoadWAV("empty"),
            Mix_LoadWAV("dialogue\\young\\Taishou04.wav"),
        };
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
            atlasInitialBG = new Atlas(SDL_renderer, "atlas\\BG\\initialBG_%d.bmp", 1);
            atlasTowerBG = new Atlas(SDL_renderer, "atlas\\BG\\towerBG_%d.bmp", 1);
            atlasTransitionBG = new Atlas(SDL_renderer, "atlas\\BG\\transitionBG_%d.bmp", 1);
            atlasTigerBG = new Atlas(SDL_renderer, "atlas\\BG\\tigerBG_%d.bmp", 1);
			atlasCloudBG = new Atlas(SDL_renderer, "atlas\\BG\\cloudBG_%d.bmp", 1);
			atlasBossBG = new Atlas(SDL_renderer, "atlas\\BG\\bossBG_%d.bmp", 1);

			atlasMainTower = new Atlas(SDL_renderer, "atlas\\MainTower_%d.bmp", 1);
			atlasSmallTower = new Atlas(SDL_renderer, "atlas\\SmallTower_%d.bmp", 1, SDL_FLIP_HORIZONTAL);
			atlasTree = new Atlas(SDL_renderer, "atlas\\Tree_%d.bmp", 1);
			atlasWall = new Atlas(SDL_renderer, "atlas\\Wall_%d.bmp", 1);

            atlasPlayerIdleRight = new Atlas(SDL_renderer, "atlas\\Player\\player_idle_%d.bmp", 4);
            atlasPlayerIdleLeft= new Atlas(SDL_renderer, "atlas\\Player\\player_idle_%d.bmp", 4, SDL_FLIP_HORIZONTAL);
            atlasPlayerRunRight = new Atlas(SDL_renderer, "atlas\\Player\\run_%d.bmp", 6);
            atlasPlayerRunLeft = new Atlas(SDL_renderer, "atlas\\Player\\run_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasPlayerUseArrowRight = new Atlas(SDL_renderer, "atlas\\Player\\useArrow_%d.bmp", 3);
            atlasPlayerUseArrowLeft = new Atlas(SDL_renderer, "atlas\\Player\\useArrow_%d.bmp", 3, SDL_FLIP_HORIZONTAL);

            atlasNpcSuShi_old = new Atlas(SDL_renderer, "atlas\\SuShi01_%d.bmp", 2);
			atlasNpcSuShi_young = new Atlas(SDL_renderer, "atlas\\SuShi02_%d.bmp", 1);
			atlasNpcOldman = new Atlas(SDL_renderer, "atlas\\Oldman_%d.bmp", 2);


            atlasBlock_Grass = new Atlas(SDL_renderer, "atlas\\block_Grass_%d.bmp", 1);
			atlasBlock_GrassUnder = new Atlas(SDL_renderer, "atlas\\block_GrassUnder_%d.bmp", 1);
            atlasBlock_IceGrass = new Atlas(SDL_renderer, "atlas\\block_Ice_%d.bmp", 1);
			atlasBlock_IceGrassUnder = new Atlas(SDL_renderer, "atlas\\Block_IceUnder_%d.bmp", 1);
            atlasBlock_Ice = new Atlas(SDL_renderer, "atlas\\block_Ice_%d.bmp", 1);
			atlasBlock_Cloud = new Atlas(SDL_renderer, "atlas\\block_Cloud_%d.bmp", 1);
			atlasBlock_JumpPad = new Atlas(SDL_renderer, "atlas\\block_JumpPad_%d.bmp", 1);
			atlasBlock_SavePoint = new Atlas(SDL_renderer, "atlas\\block_SavePoint_%d.bmp", 1);
			atlasBlock_Teleport = new Atlas(SDL_renderer, "atlas\\block_Teleport_%d.bmp", 1);
            atlasBlock_Mist01 = new Atlas(SDL_renderer, "atlas\\Block_Mist01_%d.bmp", 1);
			atlasBlock_Air = new Atlas(SDL_renderer, "atlas\\block_Air_%d.bmp", 1);
			atlasBlock_Board = new Atlas(SDL_renderer, "atlas\\block_Board_%d.bmp", 1);
			atlasBlock_Dead = new Atlas(SDL_renderer, "atlas\\block_Dead_%d.bmp", 1);

            atlasHitBoxRight = new Atlas(SDL_renderer, "atlas\\hit_%d.bmp", 3);
            atlasHitBoxLeft = new Atlas(SDL_renderer, "atlas\\hit_%d.bmp", 3, SDL_FLIP_HORIZONTAL);
            atlasArrowRight = new Atlas(SDL_renderer, "atlas\\arrow_%d.bmp", 2);
            atlasArrowLeft = new Atlas(SDL_renderer, "atlas\\arrow_%d.bmp", 2, SDL_FLIP_HORIZONTAL);
            atlasBell = new Atlas(SDL_renderer, "atlas\\bell_%d.bmp", 1);   
			atlasDrum = new Atlas(SDL_renderer, "atlas\\drum_%d.bmp", 1);

            atlasEnemyDog = new Atlas(SDL_renderer, "atlas\\enemy01_%d.bmp", 3);
            atlasEnemyDogRunRight = new Atlas(SDL_renderer, "atlas\\dog\\dogPatrol_%d.bmp", 7, SDL_FLIP_HORIZONTAL);
            atlasEnemyDogRunLeft = new Atlas(SDL_renderer, "atlas\\dog\\dogPatrol_%d.bmp", 7);
			atlasEnemyDogDead = new Atlas(SDL_renderer, "atlas\\dog\\dogDead_%d.bmp", 5);

            atlasEnemyEagle = new Atlas(SDL_renderer, "atlas\\enemy02_%d.bmp", 3);
			atlasEnemyEagleFlyRight = new Atlas(SDL_renderer, "atlas\\eagle\\eaglePatrol_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
			atlasEnemyEagleFlyLeft = new Atlas(SDL_renderer, "atlas\\eagle\\eaglePatrol_%d.bmp", 6);
			atlasEnemyEagleDead = new Atlas(SDL_renderer, "atlas\\eagle\\eagleDead_%d.bmp", 5);
            atlasEnemyDead = new Atlas(SDL_renderer, "atlas\\enemyDead_%d.bmp", 3);

            atlasEnemyTigerIdleRight = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Idle_%d.bmp", 1, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerIdleLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Idle_%d.bmp", 1);
            atlasEnemyTigerMoveRight = new Atlas(SDL_renderer, "atlas\\Tiger\\run\\Tiger_run_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerMoveLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\run\\Tiger_run_%d.bmp", 6);
            atlasEnemyTigerRetreatRight = new Atlas(SDL_renderer, "atlas\\Tiger\\run\\Tiger_retreat_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerRetreatLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\run\\Tiger_retreat_%d.bmp", 6);
            atlasEnemyTigerAttackRight = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Attack_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerAttackLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Attack_%d.bmp", 6);
            atlasEnemyTigerBiteBoxRight = new Atlas(SDL_renderer, "atlas\\Tiger\\bite_%d.bmp", 5);
            atlasEnemyTigerBiteBoxLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\bite_%d.bmp", 5, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerJumpRight = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Jump_%d.bmp", 4, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerJumpLeft = new Atlas(SDL_renderer, "atlas\\Tiger\\tiger_Jump_%d.bmp", 4);
            atlasEnemyTigerDead = new Atlas(SDL_renderer, "atlas\\Tiger\\tigerDead_%d.bmp", 5, SDL_FLIP_HORIZONTAL);

            atlasEnemyBossIdle = new Atlas(SDL_renderer, "atlas\\Boss\\boss_idle_%d.bmp", 3);
            atlasEnemyBossLaser = new Atlas(SDL_renderer, "atlas\\Boss\\boss_laser_%d.bmp", 4);
            atlasEnemyBossBarrage = new Atlas(SDL_renderer, "atlas\\Boss\\boss_laser_%d.bmp", 4);
            atlasEnemyBossWeak = new Atlas(SDL_renderer, "atlas\\Boss\\boss_weak_%d.bmp", 3);
            atlasLaser = new Atlas(SDL_renderer, "atlas\\Boss\\laser_%d.bmp", 1);
            atlasBarrage = new Atlas(SDL_renderer, "atlas\\Boss\\barrage_%d.bmp", 1);

            atlasDropItem_Alcohol = new Atlas(SDL_renderer, "atlas\\dropItem_Alcohol_%d.bmp", 1);
			atlasDropItem_Arrow = new Atlas(SDL_renderer, "atlas\\dropItem_Arrow_%d.bmp", 1);
            atlasDropItem_Sword = new Atlas(SDL_renderer, "atlas\\dropItem_Sword_%d.bmp", 1);
            atlasDropItem_DoubleJump = new Atlas(SDL_renderer, "atlas\\dropItem_DoubleJump_%d.bmp", 1);
			atlasDropItem_Potion = new Atlas(SDL_renderer, "atlas\\dropItem_Potion_%d.bmp", 1);

            atlasDialogue_giveArrow = new Atlas(SDL_renderer, "atlas\\dialogue\\SuShi_Arrow\\Dialogue02_%d.bmp", 5);
            atlasDialogue_alcohol = new Atlas(SDL_renderer, "atlas\\dialogue\\SuShi_Alcohol\\Dialogue03_%d.bmp", 5);
            atlasDialogue_OldMan = new Atlas(SDL_renderer, "atlas\\dialogue\\OldMan\\Dialogue01_%d.bmp", 6);
            atlasDialogue_Young = new Atlas(SDL_renderer, "atlas\\dialogue\\SuShi_Young\\Dialogue04_%d.bmp", 7);
        }
        {
            // 按钮
            std::vector<Button*> gameButtonVec = {
                new Button(1180, 0, 100, 100, Button::Name::menu_Continue, new Image(SDL_renderer, "image\\menu_continue.bmp"))
            };
            gameScene = new GameScene(new Image(SDL_renderer, "image\\GameBackground.bmp"), gameButtonVec);
        }
        // 选项场景
        std::vector<Button*> optionButtonVec = {};
        optionScene = new OptionScene(new Image(SDL_renderer, "image\\OptionBackground.bmp"), optionButtonVec);

        sceneManager = new SceneManager(menuScene); // 创建sceneManager
        sceneManager->getCurrentScene()->onEnter();
    }
    
    return true;
}
