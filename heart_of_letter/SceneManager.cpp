#include "SceneManager.h"

extern MenuScene* menuScene;
extern GameScene* gameScene;

SceneManager::SceneManager() : currentScene(nullptr)
{
    currentScene = menuScene;
}

void SceneManager::setCurrentScene(Scene* scene)
{
    currentScene->onExit();
    currentScene = scene;
    currentScene->onEnter();
}
