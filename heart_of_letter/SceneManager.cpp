#include "SceneManager.h"

extern Scene* menuScene;
extern Scene* gameScene;

void SceneManager::setCurrentScene(Scene* scene)
{
    currentScene = scene;
}

void SceneManager::switchTo(SceneType sceneType)
{
    switch (sceneType) {
    case SceneType::Menu:
        currentScene = menuScene;
        break;
    case SceneType::Game:
        currentScene = gameScene;
        break;
    case SceneType::Option:
        break;
    }
}

