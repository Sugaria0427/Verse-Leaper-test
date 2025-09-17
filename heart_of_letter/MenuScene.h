#pragma once
#include"Scene.h"
#include"SceneManager.h"

class MenuScene :
    public Scene
{
public:
    MenuScene(Image* backgroundImage, std::vector<Button*>& btnVec) : Scene(backgroundImage, btnVec) {}
    void draw(SDL_Renderer* SDL_renderer)override;
    void handleEvent(SDL_Event &event) override;
    void handleState(MouseInput &msInput) override;
};

