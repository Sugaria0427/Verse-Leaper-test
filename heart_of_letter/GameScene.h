#pragma once
#include "Scene.h"
#include"SceneManager.h"

class GameScene :
    public Scene
{
public:
    GameScene(Image* backgroundImage, std::vector<Button*>& btnVec, std::vector<GameObject*>& gameObjVec) 
        : Scene(backgroundImage, btnVec, gameObjVec) {}
    void handleEvent(SDL_Event& event) override;
    void handleState(MouseInput& msInput) override;
};

