#include "GameScene.h"

extern SceneManager* sceneManager;
extern SDL_Renderer* SDL_renderer;
extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;
extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;
extern Atlas* atlasDropItem01;
extern Atlas* atlasNpc01;
extern Atlas* atlasNpc02;
extern Atlas* atlasBlock;
extern Atlas* atlasEnemy01;
extern Atlas* atlasEnemy02;

extern Mix_Music* music_gameBgm;
extern Mix_Chunk* sound_jump;
extern Mix_Chunk* sound_run;
extern Mix_Chunk* sound_hit;
extern std::vector<Mix_Chunk*> dialogueVec01;
extern std::vector<Mix_Chunk*> dialogueVec02;


void GameScene::handleEvent(SDL_Event& event) {
    switch (event.type) {
    // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_RIGHT) {
            sceneManager->switchTo(SceneManager::SceneType::Menu);
        }
        else if (event.button.button == SDL_BUTTON_LEFT && !(dialogueBox->isExist())) {
            // 鼠标左键抬起且未弹出对话框，检查是否处于NPC框中（即是否点击npc）
            for (GameObject* obj : GameObjManager::instance()->getVec()) {
                if (obj->getTag() == GameObject::Tag::Npc01 
                    && obj->getBox()->isPointOn(event.motion.x / camera->getZoom() + camera->getX(), event.motion.y / camera->getZoom() + camera->getY())) {
                    // 点击npc01，触发对话框
                    dialogueBox->setDialogueVec(dialogueVec01);
                    dialogueBox->setAtlas(atlasDialogue01);
                    dialogueBox->setExist(true);
					Mix_HaltChannel(-1);
					dialogueBox->playDialogue(0);
                    GameObjManager::instance()->getPlayer()->setSpeedX(0);
                }
                else if (obj->getTag() == GameObject::Tag::Npc02
                    && obj->getBox()->isPointOn(event.motion.x / camera->getZoom() + camera->getX(), event.motion.y / camera->getZoom() + camera->getY())) {
                    // 点击了Npc02
                    dialogueBox->setDialogueVec(dialogueVec02);
                    dialogueBox->setAtlas(atlasDialogue02);
                    dialogueBox->setExist(true);
                    Mix_HaltChannel(-1);
					dialogueBox->playDialogue(0);
                    GameObjManager::instance()->getPlayer()->setSpeedX(0);
                }
                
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
            if (event.key.keysym.scancode == SDL_SCANCODE_SPACE             // 按下空格（跳跃键）
                && GameObjManager::instance()->getPlayer()->getSpeed().getY() == 0) {
                if (event.key.repeat == 0) {
                    GameObjManager::instance()->getPlayer()->addSpeed(0, -25);
                    Mix_PlayChannel(-1, sound_jump, 0);
                }
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_J                 // 按下j键（攻击键）
                && event.key.repeat == 0                                    // 且不是重复按键
                && GameObjManager::instance()->getPlayer()->isExist()    // 且player存在
                ) {
                // 获取Player
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                if (!player->isUsingSword()) {
                    // 攻击冷却
                    player->setUsingSword(true);
                    player->getAttackCD()->resume();    // 开始攻击冷却计时
                    // 根据Player面朝方向选择图集
                    if (player->getIsFacingRight()) {
                        player->getHitBoxAnimation()->setAtlas(atlasHitBoxRight);
                    }
                    else {
                        player->getHitBoxAnimation()->setAtlas(atlasHitBoxLeft);
                    }
                    player->getHitBoxAnimation()->reset();
                    // 使hitbox存在
                    player->getHitBox()->setCollidable(true);
                    // 调整位置
                    if (player->getIsFacingRight()) {
                        player->getHitBox()->setBox(
                            player->getBoxX(),
                            player->getBoxY() + player->getBoxHeight() * 0.2,
                            player->getBoxWidth() * 3,
                            player->getBoxHeight() / 1.5);
                    }
                    else {
                        player->getHitBox()->setBox(
                            player->getBoxX() - player->getBoxWidth() * 2.0,
                            player->getBoxY() + player->getBoxHeight() * 0.2,
                            player->getBoxWidth() * 3,
                            player->getBoxHeight() / 1.5
                        );
                    }
                    // 播放攻击音效
                    Mix_PlayChannel(-1, sound_hit, 0);
                }
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_K && event.key.repeat == 0 && GameObjManager::instance()->getPlayer()->hasAlcohol()) {
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                player->useAlcohol();

            }
            if (event.key.keysym.scancode == SDL_SCANCODE_L                 // 按下j键（攻击键）
                && event.key.repeat == 0                                    // 且不是重复按键
                && GameObjManager::instance()->getPlayer()->hasArrow()      // 且获得了弓箭技能
                && GameObjManager::instance()->getPlayer()->isExist()       // 且player存在
                ) {
                Player* player = dynamic_cast<Player*>(GameObjManager::instance()->getPlayer());
                player->useArrow();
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
            // 对话框未弹出，主角可移动
            bool prevRunning = isRunning;   // 上一帧运动状态：用于控制走路音效的播放与暂停
            isRunning = false;
            GameObjManager::instance()->getPlayer()->setSpeedX(0);
            if (kbState[SDL_SCANCODE_A]) {
                GameObjManager::instance()->getPlayer()->addSpeed(-1, 0);   // 向左移动
                isRunning = true;
            }
            if (kbState[SDL_SCANCODE_D]) {
                GameObjManager::instance()->getPlayer()->addSpeed(1, 0);    // 向右移动
                isRunning = true;
            }
            if (isRunning && !prevRunning) {// 开始移动
                runSoundChannel = Mix_PlayChannel(-1, sound_run, -1);
            }
            else if (!isRunning && prevRunning) {// 停止移动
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
    for (GameObject* obj : GameObjManager::instance()->getVec()) {
        // 更新位置坐标与动画
        obj->update(delta);
    }
    // 更新摄像机位置坐标
    camera->setX(GameObjManager::instance()->getPlayer()->getBoxCenterX() - ((camera->getWidth() / 2) / camera->getZoom()));
    camera->setY(GameObjManager::instance()->getPlayer()->getBoxCenterY() - ((camera->getHeight() / 2) / camera->getZoom()));
    // 更新碰撞箱位置
    CollisionManager::instance()->updateCollision();
}

void GameScene::onEnter(){
    // 对话框创建
    dialogueBox = new DialogueBox(90, 420, 1100, 250);
    // 游戏对象创建
    GameObjManager::instance()->initPlayer(new Player(
        GameObject::Tag::Player,
        new Animation(atlasPlayerIdleRight, 100), 
        new Animation(atlasHitBoxRight, 100), 
        new Animation(atlasArrowRight, 100),
        new Box(3000, 1500, 110, 230),
        5, 
        1)
    );
 //   GameObjManager::instance()->addGameObj(new Npc(GameObject::Tag::Npc01, new Animation(atlasNpc01, 300), new Box(3600, 1500, 230, 230)));
	//GameObjManager::instance()->addGameObj(new Npc(GameObject::Tag::Npc02, new Animation(atlasNpc02, 300), new Box(3000, 1500, 230, 230)));
 //   GameObjManager::instance()->addGameObj(new Block(GameObject::Tag::Block01, new Animation(atlasBlock, 1000), new Box(0, 2000, 7000, 1000)));
 //   GameObjManager::instance()->addGameObj(new Enemy(GameObject::Tag::Enemy01, new Animation(atlasEnemy01, 300), new Box(3400, 1500, 200, 100)));
	//GameObjManager::instance()->addGameObj(new Enemy(GameObject::Tag::Enemy02, new Animation(atlasEnemy02, 300), new Box(4000, 1500, 200, 100)));
 //   GameObjManager::instance()->addGameObj(new DropItem(GameObject::Tag::DropItem01, new Animation(atlasDropItem01, 500), new Box(3600, 1500, 100, 100)));
    GameObjFactory::instance()->createNpc(GameObject::Tag::Npc01, 3600, 1500);
    GameObjFactory::instance()->createNpc(GameObject::Tag::Npc02, 3000, 1500);
    GameObjFactory::instance()->createBlock(GameObject::Tag::Block01, 0, 2000);
    GameObjFactory::instance()->createEnemy(GameObject::Tag::Enemy01, 3400, 1500);
    GameObjFactory::instance()->createEnemy(GameObject::Tag::Enemy02, 4000, 1500);
    GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem01, 3600, 1500);
    // 音乐播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_gameBgm, -1);

}

void GameScene::onExit() {
    // 对话框销毁
    delete dialogueBox;
    // 游戏对象销毁
    GameObjManager::instance()->clearVec();
    CollisionManager::instance()->clear();
    // 音乐暂停
    Mix_HaltMusic();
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