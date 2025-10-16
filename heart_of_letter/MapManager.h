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
    std::vector<std::vector<GameObject*>> getGameObjVec2d() { return gameObjVec2d_; }
    std::vector<std::vector<CollisionBox*>> getCollisionBoxVec2d() { return collisionBoxVec2d_; }
    std::vector<GameObject*> getGameObjVec(Map map);
    std::vector<CollisionBox*> getCollisionBoxVec(Map map);

    void addGameObjVec(std::vector<GameObject*> gameObjVec);
    void addCollisionBoxVec(std::vector<CollisionBox*> collisionBoxVec);
private:
    MapManager() = default;
    ~MapManager() = default;
    static MapManager* mapManager_;
    std::vector<std::vector<GameObject*>> gameObjVec2d_;
    std::vector<std::vector<CollisionBox*>> collisionBoxVec2d_;
};

