#include "MapManager.h"

MapManager* MapManager::mapManager_ = nullptr;

std::vector<GameObject*> MapManager::getGameObjVec(Map map)
{
    return this->gameObjVec2d_[(int)map];
}


MapManager* MapManager::instance() {
    if (!mapManager_) {
        mapManager_ = new MapManager();
    }
    return mapManager_;
}

void MapManager::addGameObjVec(std::vector<GameObject*> gameObjVec)
{
    this->gameObjVec2d_.push_back(gameObjVec);
}

void MapManager::addGameObj(Map map, GameObject* gameObj)
{
    this->gameObjVec2d_[(int)map].push_back(gameObj);
}


