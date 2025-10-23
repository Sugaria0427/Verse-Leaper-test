#pragma once
#include<vector>

class GameObject;

class Map
{
public:
    Map() = default;
    ~Map() = default;
    virtual void onEnter();
    virtual void onExit();
protected:
    std::vector<GameObject*> gameObjVec_;
};

