#include "MapManager.h"

MapManager* MapManager::mapManager = nullptr;

MapManager* MapManager::instance() {
    if (!mapManager) {
        mapManager = new MapManager();
    }
    return mapManager;
}

void MapManager::addMap(std::vector<GameObject*> map)
{
    this->gameObjMap.push_back(map);
}
