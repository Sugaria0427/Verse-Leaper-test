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
    GameObject* player = nullptr;
    for (GameObject* obj : gameObjVec) {
        if (obj) {
            if (obj->getTag() == GameObject::Tag::Player) player = obj;
            else obj->beDeleted();
        }
    }
    gameObjVec.clear();
    gameObjVec.push_back(player);
}

void GameObjManager::switchObjVec(MapManager::Map map) {
    CollisionManager::instance()->clearCollisionBoxVec();
    this->clearVec();
    if (this->getPlayer() == nullptr) {
        hasInitPlayer_ = false;
    }
    else {
        GameObject* palyer = this->getPlayer();
        palyer->initPlayerCtor();
    }
    std::vector<GameObject*> vecSrc = MapManager::instance()->getGameObjVec(map);
    for (GameObject* objSrc : vecSrc) {
        GameObject* objDst = objSrc->clone();
        this->gameObjVec.push_back(objDst);
    }
}

