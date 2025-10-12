#pragma once
#include<vector>
#include"GameObject.h"

class GameObjManager
{
public:
    // 单例模式获取实例对象
    static GameObjManager* instance();
    std::vector<GameObject*> getVec() { return gameObjVec; }
    GameObject* getPlayer() { return gameObjVec[0]; }
    void initPlayer(GameObject* player) { gameObjVec[0] = player; }
    void addGameObj(GameObject* obj) { gameObjVec.push_back(obj); }

    void clearVec() {
        for (GameObject* GameObj : gameObjVec) {
            delete GameObj;
        }
        gameObjVec.clear();
        GameObject* player = nullptr;
        gameObjVec.push_back(player);
    }
    int getPlayerAD();
    void setPlayerAD(int _AD);
    void setPlayIsImproved(bool _isImproved);
private:
    GameObjManager() {
        GameObject* player = nullptr;
        gameObjVec.push_back(player);
    }
    static GameObjManager* gameObjManager;
    std::vector<GameObject*> gameObjVec;
};

