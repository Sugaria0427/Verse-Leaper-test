#include "GameObjectManager.h"
#include "Player.h"

GameObjManager* GameObjManager::gameObjManager = nullptr;

GameObjManager* GameObjManager::instance() {
    if (!gameObjManager) {
        gameObjManager = new GameObjManager();
    }
    return gameObjManager;
}

void GameObjManager::clearVec()
{
    GameObject* player = nullptr;
    for (GameObject* obj : gameObjVec) {
        if (obj) {
            if (obj->getTag() == Tag::Player) player = obj;
            else obj->beDeleted();
        }
    }
    gameObjVec.clear();
    gameObjVec.push_back(player);
}

void GameObjManager::switchObjVec() {
    // 清理现有对象
    CollisionManager::instance()->clearCollisionBoxVec();
    this->clearVec();
    if (this->getPlayer() == nullptr) {
        Player* palyer = new Player(Tag::Player,
            new Animation(atlasPlayerIdleRight, 100),
            new Animation(atlasHitBoxRight, 100),
            new Animation(atlasArrowRight, 100),
            new Box(0, 0, 110, 230),
            5,
            1
        );
        GameObjManager::instance()->initPlayer(palyer);
        GameObjManager::instance()->setInitPlayer(true);
    }
    else {
        GameObject* player = this->getPlayer();
        player->initPlayerCtor();
    }
    // 更换地图对象
    std::vector<GameObject*> vecSrc = MapManager::instance()->getCurrentMap()->getGameObjVec();
    for (GameObject* objSrc : vecSrc) {
        GameObject* objDst = objSrc->clone();
        this->gameObjVec.push_back(objDst);
    }
}

