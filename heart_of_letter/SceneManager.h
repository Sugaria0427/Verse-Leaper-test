#pragma once
#include"Scene.h"
#include"MenuScene.h"
#include"GameScene.h"

class SceneManager
{
public:
    // ctor & dtor
    SceneManager();
    ~SceneManager() {
        currentScene = nullptr;
    }
    // getters & setters
    Scene* getCurrentScene() { return currentScene; }
    void setCurrentScene(Scene* scene);
private:
    Scene* currentScene;
};

