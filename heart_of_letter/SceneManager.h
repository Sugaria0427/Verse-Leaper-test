#pragma once
#include"Scene.h"

class SceneManager
{
public:
    enum class SceneType
    {
        Menu,
        Game,
        Option
    };
    // ctor & dtor
    SceneManager(Scene* _currentScene) :currentScene(_currentScene) {}
    ~SceneManager() {
        currentScene = nullptr;
    }
    // getters & setters
    Scene* getCurrentScene() { return currentScene; }
    void setCurrentScene(Scene* scene);
    void switchTo(SceneType sceneType);
private:
    Scene* currentScene;
};

