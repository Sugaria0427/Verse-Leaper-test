#include "GameObjectManager.h"

GameObjManager* GameObjManager::gameObjManager = nullptr;

GameObjManager* GameObjManager::instance() {
    if (!gameObjManager) {
        gameObjManager = new GameObjManager();
    }
    return gameObjManager;
}

int GameObjManager::getPlayerAD(){
    return gameObjVec[0]->getAD();
}

void GameObjManager::setPlayerAD(int _AD)
{
    gameObjVec[0]->setAD(_AD);
}

void GameObjManager::setPlayIsImproved(bool _isImproved)
{
    gameObjVec[0]->setIsImproved(_isImproved);
}
