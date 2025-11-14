#include"mainHead.h"

#include"Panel.h"

int main() {
    try {
        Panel::Instance().initSDL();
    }
    catch (const SDLInitException& e) {
        std::cout << e.what() << std::endl;
    }

    renderer = new Renderer();

    MouseInput msInput = { NULL, NULL };    // 初始化鼠标坐标
    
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
        renderer->draw(Panel::Instance().getSDLRenderer(), sceneManager->getCurrentScene());  // 渲染场景
        SDL_RenderPresent(Panel::Instance().getSDLRenderer());    // 更新窗口显示
        
        // 帧率控制
        end = SDL_GetTicks64();
        delay = FT - (end - start);
        if (delay > 0){
            SDL_Delay(delay);
        }
        delta = (end - start) + (delay > 0 ? delay : 0);
    }

    // 销毁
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
            new Button(567, 357, 159, 53, Button::Name::menu_Continue, new Image("image\\menu_continue.bmp")),
            new Button(567, 415, 158, 55, Button::Name::menu_Start, new Image("image\\menu_start.bmp")),
            new Button(567, 474, 158, 53, Button::Name::menu_Option, new Image("image\\menu_option.bmp")),
            new Button(567, 532, 158, 53, Button::Name::menu_Quit, new Image("image\\menu_quit.bmp"))
        };
        menuScene = new MenuScene(new Image("image\\MenuBackground.bmp"), menuButtonVec);
        // 游戏场景
        {
            // 赋值图集对象
            atlasInitialBG = new Atlas("atlas\\BG\\initialBG_%d.bmp", 1);
            atlasTowerBG = new Atlas("atlas\\BG\\towerBG_%d.bmp", 1);
            atlasTransitionBG = new Atlas("atlas\\BG\\transitionBG_%d.bmp", 1);
            atlasTigerBG = new Atlas("atlas\\BG\\tigerBG_%d.bmp", 1);
			atlasCloudBG = new Atlas("atlas\\BG\\cloudBG_%d.bmp", 1);
			atlasBossBG = new Atlas("atlas\\BG\\bossBG_%d.bmp", 1);

			atlasMainTower = new Atlas("atlas\\MainTower_%d.bmp", 1);
			atlasSmallTower = new Atlas("atlas\\SmallTower_%d.bmp", 1, SDL_FLIP_HORIZONTAL);
			atlasTree = new Atlas("atlas\\Tree_%d.bmp", 1);
			atlasWall = new Atlas("atlas\\Wall_%d.bmp", 1);

            atlasPlayerIdleRight = new Atlas("atlas\\Player\\player_idle_%d.bmp", 4);
            atlasPlayerIdleLeft= new Atlas("atlas\\Player\\player_idle_%d.bmp", 4, SDL_FLIP_HORIZONTAL);
            atlasPlayerRunRight = new Atlas("atlas\\Player\\run_%d.bmp", 6);
            atlasPlayerRunLeft = new Atlas("atlas\\Player\\run_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasPlayerUseArrowRight = new Atlas("atlas\\Player\\useArrow_%d.bmp", 3);
            atlasPlayerUseArrowLeft = new Atlas("atlas\\Player\\useArrow_%d.bmp", 3, SDL_FLIP_HORIZONTAL);

            atlasNpcSuShi_old = new Atlas("atlas\\SuShi01_%d.bmp", 2);
			atlasNpcSuShi_young = new Atlas("atlas\\SuShi02_%d.bmp", 1);
			atlasNpcOldman = new Atlas("atlas\\Oldman_%d.bmp", 2);


            atlasBlock_Grass = new Atlas("atlas\\block_Grass_%d.bmp", 1);
			atlasBlock_GrassUnder = new Atlas("atlas\\block_GrassUnder_%d.bmp", 1);
            atlasBlock_IceGrass = new Atlas("atlas\\block_Ice_%d.bmp", 1);
			atlasBlock_IceGrassUnder = new Atlas("atlas\\Block_IceUnder_%d.bmp", 1);
            atlasBlock_Ice = new Atlas("atlas\\block_Ice_%d.bmp", 1);
			atlasBlock_Cloud = new Atlas("atlas\\block_Cloud_%d.bmp", 1);
			atlasBlock_JumpPad = new Atlas("atlas\\block_JumpPad_%d.bmp", 1);
			atlasBlock_SavePoint = new Atlas("atlas\\block_SavePoint_%d.bmp", 1);
			atlasBlock_Teleport = new Atlas("atlas\\block_Teleport_%d.bmp", 1);
            atlasBlock_Mist01 = new Atlas("atlas\\Block_Mist01_%d.bmp", 1);
			atlasBlock_Air = new Atlas("atlas\\block_Air_%d.bmp", 1);
			atlasBlock_Board = new Atlas("atlas\\block_Board_%d.bmp", 1);
			atlasBlock_Dead = new Atlas("atlas\\block_Dead_%d.bmp", 1);

            atlasHitBoxRight = new Atlas("atlas\\hit_%d.bmp", 3);
            atlasHitBoxLeft = new Atlas("atlas\\hit_%d.bmp", 3, SDL_FLIP_HORIZONTAL);
            atlasArrowRight = new Atlas("atlas\\arrow_%d.bmp", 2);
            atlasArrowLeft = new Atlas("atlas\\arrow_%d.bmp", 2, SDL_FLIP_HORIZONTAL);
            atlasBell = new Atlas("atlas\\bell_%d.bmp", 1);   
			atlasDrum = new Atlas("atlas\\drum_%d.bmp", 1);

            atlasEnemyDog = new Atlas("atlas\\enemy01_%d.bmp", 3);
            atlasEnemyDogRunRight = new Atlas("atlas\\dog\\dogPatrol_%d.bmp", 7, SDL_FLIP_HORIZONTAL);
            atlasEnemyDogRunLeft = new Atlas("atlas\\dog\\dogPatrol_%d.bmp", 7);
			atlasEnemyDogDead = new Atlas("atlas\\dog\\dogDead_%d.bmp", 5);

            atlasEnemyEagle = new Atlas("atlas\\enemy02_%d.bmp", 3);
			atlasEnemyEagleFlyRight = new Atlas("atlas\\eagle\\eaglePatrol_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
			atlasEnemyEagleFlyLeft = new Atlas("atlas\\eagle\\eaglePatrol_%d.bmp", 6);
			atlasEnemyEagleDead = new Atlas("atlas\\eagle\\eagleDead_%d.bmp", 5);
            atlasEnemyDead = new Atlas("atlas\\enemyDead_%d.bmp", 3);

            atlasEnemyTigerIdleRight = new Atlas("atlas\\Tiger\\tiger_Idle_%d.bmp", 1, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerIdleLeft = new Atlas("atlas\\Tiger\\tiger_Idle_%d.bmp", 1);
            atlasEnemyTigerMoveRight = new Atlas("atlas\\Tiger\\run\\Tiger_run_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerMoveLeft = new Atlas("atlas\\Tiger\\run\\Tiger_run_%d.bmp", 6);
            atlasEnemyTigerRetreatRight = new Atlas("atlas\\Tiger\\run\\Tiger_retreat_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerRetreatLeft = new Atlas("atlas\\Tiger\\run\\Tiger_retreat_%d.bmp", 6);
            atlasEnemyTigerAttackRight = new Atlas("atlas\\Tiger\\tiger_Attack_%d.bmp", 6, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerAttackLeft = new Atlas("atlas\\Tiger\\tiger_Attack_%d.bmp", 6);
            atlasEnemyTigerBiteBoxRight = new Atlas("atlas\\Tiger\\bite_%d.bmp", 5);
            atlasEnemyTigerBiteBoxLeft = new Atlas("atlas\\Tiger\\bite_%d.bmp", 5, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerJumpRight = new Atlas("atlas\\Tiger\\tiger_Jump_%d.bmp", 4, SDL_FLIP_HORIZONTAL);
            atlasEnemyTigerJumpLeft = new Atlas("atlas\\Tiger\\tiger_Jump_%d.bmp", 4);
            atlasEnemyTigerDead = new Atlas("atlas\\Tiger\\tigerDead_%d.bmp", 5, SDL_FLIP_HORIZONTAL);

            atlasEnemyBossIdle = new Atlas("atlas\\Boss\\boss_idle_%d.bmp", 3);
            atlasEnemyBossLaser = new Atlas("atlas\\Boss\\boss_laser_%d.bmp", 4);
            atlasEnemyBossBarrage = new Atlas("atlas\\Boss\\boss_laser_%d.bmp", 4);
            atlasEnemyBossWeak = new Atlas("atlas\\Boss\\boss_weak_%d.bmp", 3);
            atlasLaser = new Atlas("atlas\\Boss\\laser_%d.bmp", 1);
            atlasBarrage = new Atlas("atlas\\Boss\\barrage_%d.bmp", 1);

            atlasDropItem_Alcohol = new Atlas("atlas\\dropItem_Alcohol_%d.bmp", 1);
			atlasDropItem_Arrow = new Atlas("atlas\\dropItem_Arrow_%d.bmp", 1);
            atlasDropItem_Sword = new Atlas("atlas\\dropItem_Sword_%d.bmp", 1);
            atlasDropItem_DoubleJump = new Atlas("atlas\\dropItem_DoubleJump_%d.bmp", 1);
			atlasDropItem_Potion = new Atlas("atlas\\dropItem_Potion_%d.bmp", 1);

            atlasDialogue_giveArrow = new Atlas("atlas\\dialogue\\SuShi_Arrow\\Dialogue02_%d.bmp", 5);
            atlasDialogue_alcohol = new Atlas("atlas\\dialogue\\SuShi_Alcohol\\Dialogue03_%d.bmp", 5);
            atlasDialogue_OldMan = new Atlas("atlas\\dialogue\\OldMan\\Dialogue01_%d.bmp", 6);
            atlasDialogue_Young = new Atlas("atlas\\dialogue\\SuShi_Young\\Dialogue04_%d.bmp", 7);
        }
        {
            // 按钮
            std::vector<Button*> gameButtonVec = {
                new Button(1180, 0, 100, 100, Button::Name::menu_Continue, new Image("image\\menu_continue.bmp"))
            };
            gameScene = new GameScene(new Image("image\\GameBackground.bmp"), gameButtonVec);
        }
        // 选项场景
        std::vector<Button*> optionButtonVec = {};
        optionScene = new OptionScene(new Image("image\\OptionBackground.bmp"), optionButtonVec);

        sceneManager = new SceneManager(menuScene); // 创建sceneManager
        sceneManager->getCurrentScene()->onEnter();
    }
    
    return true;
}
