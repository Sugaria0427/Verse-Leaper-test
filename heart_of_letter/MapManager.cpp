#include "MapManager.h"

MapManager* MapManager::mapManager_ = nullptr;

std::vector<GameObject*> MapManager::getGameObjVec(Map map)
{
    return this->gameObjVec2d_[(int)map];
}

std::vector<CollisionBox*> MapManager::getCollisionBoxVec(Map map)
{
    return this->collisionBoxVec2d_[(int)map];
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

void MapManager::addCollisionBoxVec(std::vector<CollisionBox*> collisionBoxVec)
{
    this->collisionBoxVec2d_.push_back(collisionBoxVec);
}

