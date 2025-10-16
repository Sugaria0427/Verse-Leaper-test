#pragma once
#include<vector>
#include "GameObject.h"
#include "MapManager.h"

#include"Player.h"

extern Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasArrowRight;

class GameObjManager
{
public:
    // 单例模式获取实例对象
    static GameObjManager* instance();
    std::vector<GameObject*> getVec() { return gameObjVec; }
    GameObject* getPlayer() { return gameObjVec[0]; }
    
    void initPlayer(GameObject* player) { gameObjVec[0] = player; }
    void initPlayer() {
         gameObjVec[0] = new Player( GameObject::Tag::Player, 
             new Animation(atlasPlayerIdleRight, 100), 
             new Animation(atlasHitBoxRight, 100), 
             new Animation(atlasArrowRight, 100), 
             new Box(3000, 1500, 110, 230), 
             5, 
             1
         );
    }
    
    void addGameObj(GameObject* obj) { gameObjVec.push_back(obj); }

    void clearVec();

    void switchObjVec(MapManager::Map map);

private:
    GameObjManager() {
        GameObject* player = nullptr;
        gameObjVec.push_back(player);
    }
    ~GameObjManager() = default;
    static GameObjManager* gameObjManager;
    std::vector<GameObject*> gameObjVec;
private:

};

