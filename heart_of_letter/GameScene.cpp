#include "GameScene.h"

extern SceneManager* sceneManager;
extern SDL_Renderer* SDL_renderer;
extern Camera* camera;

class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;
extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;
extern Atlas* atlasNpc01;
extern Atlas* atlasNpc02;
extern Atlas* atlasEnemy01;
extern Atlas* atlasEnemy02;

extern Mix_Music* music_gameBgm;
extern Mix_Chunk* sound_jump;
extern Mix_Chunk* sound_run;
extern Mix_Chunk* sound_hit;


void GameScene::handleEvent(SDL_Event& event) {
    switch (event.type) {
    // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_RIGHT 
            && GameObjManager::instance()->getPlayer()->hasArrow() 
            && GameObjManager::instance()->getPlayer()->isExist()) {
            Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
            player->useArrow();
        }
        else if (event.button.button == SDL_BUTTON_LEFT && !(dialogueBox->isExist())) {
            // 鼠标左键抬起且未弹出对话框，检查是否处于NPC框中（即是否点击npc）
            for (GameObject* obj : GameObjManager::instance()->getVec()) {
                if (obj->getTag() == GameObject::Tag::Npc01 
                    && obj->getBox()->isPointOn(event.motion.x / camera->getZoom() + camera->getX(), event.motion.y / camera->getZoom() + camera->getY())) {
                    // 点击npc01，触发对话框
                    dialogueBox->start(DialogueBox::Dialogue::npc01);
                    GameObjManager::instance()->getPlayer()->setSpeedX(0);
                }
                else if (obj->getTag() == GameObject::Tag::Npc02
                    && obj->getBox()->isPointOn(event.motion.x / camera->getZoom() + camera->getX(), event.motion.y / camera->getZoom() + camera->getY())) {
                    // 点击了Npc02
                    dialogueBox->start(DialogueBox::Dialogue::npc02);
                    GameObjManager::instance()->getPlayer()->setSpeedX(0);
                }
            }
            if (!(dialogueBox->isExist())                                   // 按下左键且未弹出对话框
                && GameObjManager::instance()->getPlayer()->hasSword()      // 且获得了剑技能
                && GameObjManager::instance()->getPlayer()->isExist()) {    // 且player存在) 
                // 则攻击
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                player->useSword();
            }
        }
        else if (event.button.button == SDL_BUTTON_LEFT && dialogueBox->isExist()) {
            // 鼠标左键抬起且弹出对话框
            dialogueBox->next();
        }
        break;
    case SDL_MOUSEWHEEL:
        if (event.wheel.y > 0) {
            camera->setZoom(camera->getZoom() + 0.1);
        }
        else if (event.wheel.y < 0) {
            camera->setZoom(camera->getZoom() - 0.1);
        }
        break;
    // 键盘
    case SDL_KEYDOWN:
        if (this->dialogueBox->isExist()) { // 弹出对话框，仅有空格可被操控
            if (event.key.keysym.scancode == SDL_SCANCODE_SPACE) {
                dialogueBox->next();
            }
        }
        else {  // 未弹出对话框，可以操作人物
            if (event.key.keysym.scancode == SDL_SCANCODE_SPACE && event.key.repeat == 0) {
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                // 地面跳
                if (player->isOnFloor()) {
                    player->setSpeedY(GameObjManager::instance()->getPlayer()->getJumpSpeed());
                    Mix_PlayChannel(-1, sound_jump, 0);
					player->setCanDoubleJump(true);
                }
                // 空中二段跳
                if (!player->isOnFloor() && player->hasDoubleJump() && player->canDoubleJump()) {
                    player->setSpeedY(GameObjManager::instance()->getPlayer()->getJumpSpeed());
                    Mix_PlayChannel(-1, sound_jump, 0);
					player->setCanDoubleJump(false);
                }
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_K 
                && event.key.repeat == 0 
                && GameObjManager::instance()->getPlayer()->hasAlcohol()) {
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                player->useAlcohol();
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_N                 // 按下n键切换地图1
                && event.key.repeat == 0                                    // 且不是重复按键
                ) {
                this->switchMap(MapManager::Map::Map01);
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_M                 // 按下m键切换地图2
                && event.key.repeat == 0                                    // 且不是重复按键
                ) {
                this->switchMap(MapManager::Map::Map02);
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE            // 按下esc键退出到主菜单
                && event.key.repeat == 0                                    // 且不是重复按键
                ) {
                sceneManager->switchTo(SceneManager::SceneType::Menu);
            }
        }
    }
}

void GameScene::handleState(MouseInput& msInput)
{
    // 获取状态
    SDL_GetMouseState(&(msInput.mouseX), &(msInput.mouseY));
    const Uint8* kbState = SDL_GetKeyboardState(NULL);
    // 处理状态
    {
        if (!dialogueBox->isExist()) {
            Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
            // 对话框未弹出，主角可移动
            bool prevRunning = isRunning;   // 上一帧运动状态：用于控制走路音效的播放与暂停
            bool prevFalling = isFalling;
            isRunning = false;
            isFalling = GameObjManager::instance()->getPlayer()->getSpeed().getY();
            GameObjManager::instance()->getPlayer()->setSpeedX(0);
            if (kbState[SDL_SCANCODE_A]) {
                GameObjManager::instance()->getPlayer()->addSpeed(-1, 0);   // 向左移动
                isRunning = true;
            }
            if (kbState[SDL_SCANCODE_D]) {
                GameObjManager::instance()->getPlayer()->addSpeed(1, 0);    // 向右移动
                isRunning = true;
            }
            if ((isRunning && !prevRunning && player->isOnFloor()) ||               // 在地面上开始移动
				(!isFalling && prevFalling && player->isOnFloor() && isRunning)     // 从下落状态恢复到地面上并且正在移动
                ) {
                runSoundChannel = Mix_PlayChannel(-1, sound_run, -1);
            }
			else if ((!isRunning && prevRunning) || !player->isOnFloor()) {         // 停止移动或者跳起
                if (runSoundChannel != -1) {
                    Mix_HaltChannel(runSoundChannel);
                    runSoundChannel = -1;
                }
            }
        }
        // 摄像机移动
        {
            camera->setSpeed(Vector2(0, 0));
            if (kbState[SDL_SCANCODE_RIGHT]) {
                camera->addSpeed(Vector2(1, 0));
            }
            if (kbState[SDL_SCANCODE_LEFT]) {
                camera->addSpeed(Vector2(-1, 0));
            }
            if (kbState[SDL_SCANCODE_UP]) {
                camera->addSpeed(Vector2(0, -1));
            }
            if (kbState[SDL_SCANCODE_DOWN]) {
                camera->addSpeed(Vector2(0, 1));
            }
            camera->setSpeed(camera->getSpeed().getUnit());
        }
    }
}

void GameScene::draw(SDL_Renderer* SDL_renderer) {
    drawBackground(SDL_renderer);           // 绘制背景
    drawButtonVec(SDL_renderer);            // 绘制按钮
    drawGameObj(SDL_renderer);              // 绘制游戏对象
    this->dialogueBox->draw(SDL_renderer);  // 绘制对话框
    CollisionManager::instance()->onDebugDraw(SDL_renderer);    // debug模式绘制碰撞箱
}

void GameScene::update(int delta) {
    // 更新游戏对象
    for (GameObject* &obj : GameObjManager::instance()->getVec()) {
        // 更新位置坐标与动画
        obj->update(delta);
    }
    // 更新碰撞箱位置
    CollisionManager::instance()->updateCollision();
    // 更新摄像机位置坐标
    int x = 0;
    int y = 0;
    int width = 5000;
    int height = 2500;
    if ((GameObjManager::instance()->getPlayer()->getBoxCenterX() - ((camera->getWidth() / 2) / camera->getZoom())) < x) 
        camera->setX(x);
    else if((GameObjManager::instance()->getPlayer()->getBoxCenterX() + ((camera->getWidth() / 2) / camera->getZoom())) > width)
        camera->setX(width - camera->getWidth() / camera->getZoom());
    else 
        camera->setX(GameObjManager::instance()->getPlayer()->getBoxCenterX() - ((camera->getWidth() / 2) / camera->getZoom()));
    if ((GameObjManager::instance()->getPlayer()->getBoxCenterY() - ((camera->getHeight() / 2) / camera->getZoom())) < y)
        camera->setY(y);
    else if ((GameObjManager::instance()->getPlayer()->getBoxCenterY() + ((camera->getHeight() / 2) / camera->getZoom())) > height)
        camera->setY(height - camera->getHeight() / camera->getZoom());
    else 
        camera->setY(GameObjManager::instance()->getPlayer()->getBoxCenterY() - ((camera->getHeight() / 2) / camera->getZoom()));    
	// 检测玩家是否死亡，若死亡则切换至最后存档点地图
    Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
    if (GameObjManager::instance()->getPlayer()->getIsDead()) {
        this->switchMap(GameObjManager::instance()->getPlayer()->getLastSavePointMap());
        player->setBoxX(player->getLastSavePointPosition().getX());
        player->setBoxY(player->getLastSavePointPosition().getY());
        player->setIsDead(false);
    }
    if (player->willTeleport()) {
        this->switchMap(MapManager::instance()->getCurrentMap());
		player->setWillTeleport(false);
    }
}

void GameScene::onEnter(){
    // 对话框创建
    dialogueBox = new DialogueBox(90, 420, 1100, 250);
    // 不同地图游戏对象创建
    // 图一
    MapManager::instance()->addGameObjVec({
        GameObjFactory::instance()->createNpc(GameObject::Tag::Npc01, 3000, 1500),
        GameObjFactory::instance()->createNpc(GameObject::Tag::Npc02, 2000, 1500),
        GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Ice, 1000, 1500),
        GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Mist01, 3000, 1000),
        GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Mist02, 2000, 1000),
        GameObjFactory::instance()->createEnemy(GameObject::Tag::Enemy01, 3400, 1500),
		GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Cloud, 3000, 1200),
		GameObjFactory::instance()->createBlock(GameObject::Tag::Block_JumpPad, 3900, 1800),
		GameObjFactory::instance()->createBlock(GameObject::Tag::Block_SavePoint, 1800, 1900),
        GameObjFactory::instance()->createBlock(GameObject::Tag::Block_SavePoint, 2050, 1900),
        GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Teleport, 3600, 1900)
        });
    GameObjFactory::instance()->createBlockAreaInMap(MapManager::Map::Map01, GameObject::Tag::Block_Grass, 0, 2000, 2, 20),
    CollisionManager::instance()->clearCollisionBoxVec();
    // 图二
    MapManager::instance()->addGameObjVec({
        GameObjFactory::instance()->createNpc(GameObject::Tag::Npc01, 2500, 1500),
        GameObjFactory::instance()->createNpc(GameObject::Tag::Npc01, 3600, 1500),
        GameObjFactory::instance()->createEnemy(GameObject::Tag::Enemy02, 4000, 1500),
        GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_DoubleJump, 3600, 1500),
		GameObjFactory::instance()->createBlock(GameObject::Tag::Block_Teleport2, 4200, 1900)
        });
    GameObjFactory::instance()->createBlockAreaInMap(MapManager::Map::Map02, GameObject::Tag::Block_Ice, 0, 2000, 2, 20),
    CollisionManager::instance()->clearCollisionBoxVec();
    // 游戏对象创建
    this->switchMap(MapManager::Map::Map01);
    // 音乐播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_gameBgm, -1);
}

void GameScene::onExit() {
    // 对话框销毁
    delete dialogueBox;
    // 游戏对象销毁
    GameObjManager::instance()->clearVec();
    CollisionManager::instance()->clearCollisionBoxVec();
    // 音乐暂停
    Mix_HaltMusic();
}

void GameScene::switchMap(MapManager::Map map) {
    GameObjManager::instance()->switchObjVec(map);
    if (!GameObjManager::instance()->hasInitPlayer()) {
        Player* palyer = new Player(GameObject::Tag::Player,
            new Animation(atlasPlayerIdleRight, 100),
            new Animation(atlasHitBoxRight, 100),
            new Animation(atlasArrowRight, 100),
            new Box(0, 0, 110, 230),
            5,
            1
        );
        GameObjManager::instance()->initPlayer(palyer);
        GameObjManager::instance()->setInitPlayer(true);
    }
}

void GameScene::drawGameObj(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : GameObjManager::instance()->getVec()) {
        GameObj->draw(SDL_renderer);
    }
	GameObjManager::instance()->getPlayer()->draw(SDL_renderer);
}

void GameScene::drawBackground(SDL_Renderer* SDL_renderer) {
    SDL_Rect* winWect = camera->getWindowRect();
    SDL_RenderCopy(SDL_renderer, this->backgroundImage->getImgTexture(), winWect, NULL);
    delete winWect;
}