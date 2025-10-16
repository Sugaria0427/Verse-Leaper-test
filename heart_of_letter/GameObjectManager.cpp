#include "GameObjectManager.h"

GameObjManager* GameObjManager::gameObjManager = nullptr;

GameObjManager* GameObjManager::instance() {
    if (!gameObjManager) {
        gameObjManager = new GameObjManager();
    }
    return gameObjManager;
}

void GameObjManager::clearVec()
{
    for (GameObject* GameObj : gameObjVec) {
        delete GameObj;
    }
    gameObjVec.clear();
    GameObject* player = nullptr;
    gameObjVec.push_back(player);
    initPlayer();
}

void GameObjManager::switchObjVec(MapManager::Map map)
{
    CollisionManager::instance()->moveVecIntoMap();
    this->clearVec();
    std::vector<GameObject*> vecSrc = MapManager::instance()->getGameObjVec(map);
    for (GameObject* objSrc : vecSrc) {
        GameObject* objDst = objSrc->clone();
        this->gameObjVec.push_back(objDst);
    }
}

