#include "GameObjFactory.h"

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;
extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;
extern Atlas* atlasDropItem_Alcohol;
extern Atlas* atlasNpc01;
extern Atlas* atlasNpc02;
extern Atlas* atlasBlock_Grass;
extern Atlas* atlasBlock_Ice;
extern Atlas* atlasBlock_Cloud;
extern Atlas* atlasBlock_JumpPad;
extern Atlas* atlasBlock_SavePoint;
extern Atlas* atlasBlock_Teleport;
extern Atlas* atlasBlock_Mist01;
extern Atlas* atlasBlock_Mist02;
extern Atlas* atlasEnemyDog;
extern Atlas* atlasEnemyEagle;

GameObjFactory* GameObjFactory::gameObjFactory = nullptr;

GameObjFactory* GameObjFactory::instance() {
    if (!gameObjFactory) {
        gameObjFactory = new GameObjFactory();
    }
    return gameObjFactory;
}

Npc* GameObjFactory::createNpc(GameObject::Tag tag, int x, int y)
{
    Npc* temp;
    switch(tag) {
    case GameObject::Tag::Npc01:
		temp = new Npc(tag, new Animation(atlasNpc01, 300), new Box(x, y, 230, 230));
        return temp;
		break;
	case GameObject::Tag::Npc02:
        temp = new Npc(tag, new Animation(atlasNpc02, 300), new Box(x, y, 230, 230));
        return temp;
        break;
    default:
		std::cout << "创建错误" << std::endl;
        break;
    }
	return nullptr;
}

Enemy* GameObjFactory::createEnemy(GameObject::Tag tag, int x, int y)
{
	Enemy* temp;
    switch(tag) {
    case GameObject::Tag::Enemy_Dog:
        temp = new Enemy(tag, new Animation(atlasEnemyDog, 300), new Box(x, y, 200, 200));
        return temp;
        break;
    case GameObject::Tag::Enemy_Eagle:
        temp = new Enemy(tag, new Animation(atlasEnemyEagle, 300), new Box(x, y, 200, 200));
        return temp;
        break;
    default:
        std::cout << "创建错误" << std::endl;
        break;
    }
	return nullptr;
}

Block* GameObjFactory::createBlock(GameObject::Tag tag, int x, int y)
{
	Block* temp;
    switch (tag) {
    case GameObject::Tag::Block_Grass:
        temp =  new Block(tag, new Animation(atlasBlock_Grass, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case GameObject::Tag::Block_Ice:
        temp =  new Block(tag, new Animation(atlasBlock_Ice, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case GameObject::Tag::Block_Cloud:
        temp = new Block(tag, new Animation(atlasBlock_Cloud, 1000), new Box(x, y, 500, 500));
		temp->setExist(false);
        return temp;
        break;
    case GameObject::Tag::Block_Mist01:
        temp = new Block(tag, new Animation(atlasBlock_Mist01, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case GameObject::Tag::Block_Mist02:
        temp = new Block(tag, new Animation(atlasBlock_Mist02, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
	case GameObject::Tag::Block_JumpPad:
        temp = new Block(tag, new Animation(atlasBlock_JumpPad, 1000), new Box(x, y, 500, 200));
        return temp;
		break;
	case GameObject::Tag::Block_SavePoint:
        temp = new Block(tag, new Animation(atlasBlock_SavePoint, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    case GameObject::Tag::Block_Teleport:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, 200, 100));
        return temp;
		break;
    case GameObject::Tag::Block_Teleport2:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    default:
        std::cout << "创建错误" << std::endl;
        break;
    }
	return nullptr;
}

void GameObjFactory::createBlockRowInMap(std::string mapName, GameObject::Tag tag, int x, int y, int column)
{
    for (int i = 0; i < column; i++) {
        Block* block = createBlock(tag, x + i * 500, y);
        MapManager::instance()->addGameObj(mapName, block);
    }
}

void GameObjFactory::createBlockAreaInMap(std::string mapName, GameObject::Tag tag, int x, int y, int row, int column)
{
    for (int i = 0; i < row; i++) {
        createBlockRowInMap(mapName, tag, x, y + i * 500, column);
    }
}

DropItem* GameObjFactory::createDropItem(GameObject::Tag tag, int x, int y)
{
	DropItem* temp;
    switch (tag) {
    case GameObject::Tag::DropItem_Alcohol:
		temp = new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
	case GameObject::Tag::DropItem_Arrow:
		temp =  new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
    case GameObject::Tag::DropItem_Sword:
        temp =  new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
	case GameObject::Tag::DropItem_DoubleJump:
        temp = new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
		break;
    default:
        std::cout << "创建错误" << std::endl;
		break;
    }
	return nullptr;
}



