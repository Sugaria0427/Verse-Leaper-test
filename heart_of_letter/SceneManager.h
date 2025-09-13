#pragma once
#include"Scene.h"
#include"MenuScene.h"
#include"GameScene.h"

extern MenuScene* menuScene;
extern GameScene* gameScene;

class SceneManager
{
public:
    // ctor & dtor
    SceneManager() {
        currentScene = menuScene;
    }
    ~SceneManager() {
        if (currentScene != nullptr) {
            delete currentScene;
        }
    }

    // getters & setters
    Scene* getCurrentScene() { return currentScene; }
    void setCurrentScene(Scene* scene);
    
private:
    Scene* currentScene;
};

