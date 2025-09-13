#include "SceneManager.h"

void SceneManager::setCurrentScene(Scene* scene)
{
    currentScene->onExit();
    currentScene = scene;
    currentScene->onEnter();
}
