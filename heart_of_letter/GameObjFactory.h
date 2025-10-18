#pragma once
#include "Player.h"
#include "Npc.h"
#include "Block.h"
#include "Enemy.h"
#include "DropItem.h"

class GameObjFactory
{
public:
	static GameObjFactory* instance();
	Npc* createNpc(GameObject::Tag tag, int x, int y);
	Enemy* createEnemy(GameObject::Tag tag, int x, int y);
	Block* createBlock(GameObject::Tag tag, int x, int y);
	DropItem* createDropItem(GameObject::Tag tag, int x, int y);
	void createBlockRowInMap(MapManager::Map map, GameObject::Tag tag, int x, int y, int column);
	void createBlockAreaInMap(MapManager::Map map, GameObject::Tag tag, int x, int y, int row, int column);
private:
	GameObjFactory() {}
	static GameObjFactory* gameObjFactory;
};