#pragma once
#include <vector>
#include <iostream>
#include <unordered_map>
#include "Map.h"

class GameObject;
class CollisionBox;

class MapManager
{
public:
    static MapManager* instance();
    // getters&setters
	void setCurrentMap(std::string mapName);
	std::string getCurrentMap() const;

    std::vector<GameObject*> getGameObjVec(std::string mapName);

    void addGameObjVec(std::string mapName, std::vector<GameObject*> gameObjVec);
    void addGameObj(std::string mapName, GameObject* gameObj);
private:
    MapManager() = default;
    ~MapManager() = default;
    static MapManager* mapManager_;
    std::unordered_map<std::string, std::vector<GameObject*>> gameObjVecPool_;
    std::string currentMap_;
};