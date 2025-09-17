#pragma once
#include "Scene.h"
class GameScene :
    public Scene
{
public:
    GameScene(Image* backgroundImage, std::vector<Button*>& btnVec) : Scene(backgroundImage, btnVec) {}
};

