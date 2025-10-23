#pragma once
#include<vector>
#include"Tag.h"

class GameObject;

class Map
{
public:
    Map() = default;
    ~Map() = default;
    virtual void onEnter() {}
    virtual void onUpdate(int delta) {}
    virtual void onExit() {}
    std::vector<GameObject*>& getGameObjVec() { return gameObjVec_; }
protected:
    std::vector<GameObject*> gameObjVec_;
};