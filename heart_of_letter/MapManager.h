#pragma once
#include<vector>

extern class GameObject;

class MapManager
{
public:
    enum class Map
    {
        Map01,
        Map02
    };
    static MapManager* instance();
    void addMap(std::vector<GameObject*>);
private:
    MapManager() = default;
    ~MapManager() = default;
    static MapManager* mapManager;
    std::vector<std::vector<GameObject*>> gameObjMap;
};

