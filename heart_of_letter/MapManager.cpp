#include "MapManager.h"

MapManager* MapManager::mapManager_ = nullptr;

std::vector<GameObject*> MapManager::getGameObjVec(std::string mapName) {
    if(gameObjVecPool_.find(mapName) != gameObjVecPool_.end())
        return this->gameObjVecPool_[mapName];
    else {
        throw std::runtime_error("MapManager::getGameObjVec: mapName not found");
        return std::vector<GameObject*>();
    }
}

MapManager* MapManager::instance() {
    if (!mapManager_) 
        mapManager_ = new MapManager();
    return mapManager_;
}

void MapManager::setCurrentMap(std::string mapName) {
    currentMap_ = mapName;
}

std::string MapManager::getCurrentMap() const {
    return currentMap_;
}

void MapManager::addGameObjVec(std::string mapName, std::vector<GameObject*> gameObjVec) {
    this->gameObjVecPool_[mapName] = gameObjVec;
}

void MapManager::addGameObj(std::string mapName, GameObject* gameObj) {
    if(this->gameObjVecPool_.find(mapName) != this->gameObjVecPool_.end()) 
        this->gameObjVecPool_[mapName].push_back(gameObj);
    else 
        throw std::runtime_error("MapManager::addGameObj: mapName not found");
    
}