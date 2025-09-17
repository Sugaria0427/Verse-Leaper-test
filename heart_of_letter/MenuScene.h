#pragma once
#include "Scene.h"


class MenuScene :
    public Scene
{
public:
    MenuScene(Image* backgroundImage, std::vector<Button*>& btnVec) : Scene(backgroundImage, btnVec) {}
    void draw(SDL_Renderer* renderer)override;
};

