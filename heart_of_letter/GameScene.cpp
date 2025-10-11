#include "GameScene.h"

extern SceneManager* sceneManager;
extern SDL_Renderer* SDL_renderer;
extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasDropItem;

extern Mix_Music* music_gameBgm;
extern Mix_Chunk* sound_jump;
extern Mix_Chunk* sound_run;
extern Mix_Chunk* sound_hit;

extern Atlas* atlasNpc;
extern Atlas* atlasBlock;
extern Atlas* atlasEnemy;

void GameScene::handleEvent(SDL_Event& event)
{
    switch (event.type) {
    // 鼠标
    case SDL_MOUSEBUTTONDOWN:
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_RIGHT) {
            sceneManager->switchTo(SceneManager::SceneType::Menu);
        }
        break;
    case SDL_MOUSEWHEEL:
        if (event.wheel.y > 0) {
            camera->setZoom(camera->getZoom() + 0.1);
        }
        else if (event.wheel.y < 0) {
            camera->setZoom(camera->getZoom() - 0.1);
        }
    // 键盘
    case SDL_KEYDOWN:
        if (event.key.keysym.scancode == SDL_SCANCODE_SPACE && this->gameObjVec[0]->getSpeed().getY() == 0) {            
            if (event.key.repeat == 0) {
                this->gameObjVec[0]->addSpeed(0, -25);
                Mix_PlayChannel(-1, sound_jump, 0);
            }
        }
        if (event.key.keysym.scancode == SDL_SCANCODE_J) {
            if (event.key.repeat == 0) {
                if (this->gameObjVec[0]->getIsExist()) {
                    Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
                    player->getHitBoxAnimation()->reset();
                    player->getHitBox()->setCollidable(true);
                    Mix_PlayChannel(-1, sound_hit, 0);
                }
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
        // 主角移动
        bool prevRunning = isRunning;
        isRunning = false;
        this->gameObjVec[0]->setSpeedX(0);
        if (kbState[SDL_SCANCODE_A]) {
            this->gameObjVec[0]->addSpeed(-1, 0);   // 向左移动
            isRunning = true;  
        }  
        if (kbState[SDL_SCANCODE_D]) {
            this->gameObjVec[0]->addSpeed(1, 0);    // 向右移动
            isRunning = true;
        }
        if (isRunning && !prevRunning) {
            runSoundChannel = Mix_PlayChannel(-1, sound_run, -1);
        } else if (!isRunning && prevRunning) {
            if (runSoundChannel != -1) {
                Mix_HaltChannel(runSoundChannel);
                runSoundChannel = -1;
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
    drawBackground(SDL_renderer);
    drawButtonVec(SDL_renderer);
    drawGameObj(SDL_renderer);

    CollisionManager::instance()->onDebugDraw(SDL_renderer);
}

void GameScene::update(int delta) {
    Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
    player->getTimer()->onUpdate(delta);
    // 根据不同移动方向切换不同图集
    static bool isRight = true;
    if (gameObjVec[0]->getSpeed().getX() == 0) {
        if (isRight) {
            gameObjVec[0]->setAnimationAtlas(atlasPlayerIdleRight);
            Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
            player->getHitBoxAnimation()->setAtlas(atlasHitBoxRight);
            player->setFacingRight(true);
        }
        else {
            gameObjVec[0]->setAnimationAtlas(atlasPlayerIdleLeft);
            Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
            player->getHitBoxAnimation()->setAtlas(atlasHitBoxLeft);
            player->setFacingRight(false);
        }
    }
    else if (gameObjVec[0]->getSpeed().getX() < 0) {
        isRight = false;
        gameObjVec[0]->setAnimationAtlas(atlasPlayerRunLeft);
        Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
        player->getHitBoxAnimation()->setAtlas(atlasHitBoxLeft);
        player->setFacingRight(false);
    }
    else if (gameObjVec[0]->getSpeed().getX() > 0) {
        isRight = true;
        gameObjVec[0]->setAnimationAtlas(atlasPlayerRunRight);
        Player* player = dynamic_cast<Player*>(this->gameObjVec[0]);
        player->getHitBoxAnimation()->setAtlas(atlasHitBoxRight);
        player->setFacingRight(true);
    }

    // 更新游戏对象
    for (GameObject* obj : gameObjVec) {
        // 更新位置坐标与动画
        obj->update(delta);
    }

    // 更新摄像机位置坐标
    double cmrZoomedX = camera->getX() * camera->getZoom();
    double cmrZoomedY = camera->getY() * camera->getZoom();
    double cmrZoomedWidth = camera->getWidth() * camera->getZoom();
    double cmrZooeightmedH = camera->getHeight() * camera->getZoom();
    camera->setX(gameObjVec[0]->getBoxCenterX() - ((camera->getWidth() / 2) / camera->getZoom()));
    camera->setY(gameObjVec[0]->getBoxCenterY() - ((camera->getHeight() / 2) / camera->getZoom()));
    //camera->setX(gameObjVec[0]->getBoxX() * camera->getZoom());
    //camera->setY(gameObjVec[0]->getBoxY() * camera->getZoom());
    
    

    CollisionManager::instance()->updateCollision();
}

void GameScene::onEnter(){
    this->gameObjVec = {
       new Player(new Animation(atlasPlayerIdleRight, 100), new Animation(atlasHitBoxRight, 100), new Box(3000, 1500, 110, 230), 5, 1),
       new Npc(new Animation(atlasNpc, 300), new Box(3600, 1500, 230, 230)),
       new Block(new Animation(atlasBlock, 1000), new Box(0, 2000, 7000, 1000)),
       new Enemy(new Animation(atlasEnemy, 300), new Box(3400, 1500, 200, 100), 10),
       new DropItem(new Animation(atlasDropItem, 500), new Box(3600, 1500, 100, 100))
    };
    Mix_ResumeMusic();
    Mix_PlayMusic(music_gameBgm, -1);

}

void GameScene::onExit() {
    Mix_HaltMusic();
    for (GameObject* GameObj : this->gameObjVec) {
        delete GameObj;
    }
    this->gameObjVec.clear();
    CollisionManager::instance()->clear();
}

void GameScene::drawGameObj(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : this->gameObjVec) {
        GameObj->draw(SDL_renderer);
    }
}

void GameScene::drawBackground(SDL_Renderer* SDL_renderer) {
    SDL_Rect* winWect = camera->getWindowRect();
    SDL_RenderCopy(SDL_renderer, this->backgroundImage->getImgTexture(), winWect, NULL);
    delete winWect;
}