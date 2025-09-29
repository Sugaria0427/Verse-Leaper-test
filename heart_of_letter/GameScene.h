#pragma once
#include"Scene.h"
#include"SceneManager.h"
#include"GameObject.h"
#include<vector>
#include"Player.h"
#include"Npc.h"
#include"Block.h"
#include"Enemy.h"
#include"DropItem.h"
#include"CollisionManager.h"

class GameScene :
    public Scene
{
public:
    GameScene(Image* backgroundImage, std::vector<Button*>& btnVec, std::vector<GameObject*>& gameObjVec)
        : Scene(backgroundImage, btnVec), gameObjVec(gameObjVec){}
    void handleEvent(SDL_Event& event) override;
    void handleState(MouseInput& msInput) override;
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
    void onEnter() override;
    void onExit() override;
private:
    bool isRunning = false;
    int runSoundChannel = -1;
    std::vector<GameObject*> gameObjVec;
    void drawGameObj(SDL_Renderer* SDL_renderer);
    void drawBackground(SDL_Renderer* SDL_renderer) override;
};