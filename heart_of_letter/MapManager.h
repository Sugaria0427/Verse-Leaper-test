#pragma once
#include <vector>
#include <iostream>

extern class GameObject;
extern class CollisionBox;

class MapManager
{
public:
    enum class Map
    {
        Map01,
        Map02
    };
    static MapManager* instance();
    // getters&setters
	void setCurrentMap(Map map) { 
        currentMap_ = map; 
    }
	Map getCurrentMap() const { 
        return currentMap_; 
    }

    std::vector<std::vector<GameObject*>> getGameObjVec2d() { return gameObjVec2d_; }
    std::vector<GameObject*> getGameObjVec(Map map);

    void addGameObjVec(std::vector<GameObject*> gameObjVec);
    void addGameObj(Map map, GameObject* gameObj);
private:
    MapManager() = default;
    ~MapManager() = default;
    static MapManager* mapManager_;
	Map currentMap_ = Map::Map01;
    std::vector<std::vector<GameObject*>> gameObjVec2d_;
};