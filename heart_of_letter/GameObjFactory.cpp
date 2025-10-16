#include "GameObjFactory.h"

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;
extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;
extern Atlas* atlasDropItem01;
extern Atlas* atlasNpc01;
extern Atlas* atlasNpc02;
extern Atlas* atlasBlock;
extern Atlas* atlasEnemy01;
extern Atlas* atlasEnemy02;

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
		GameObjManager::instance()->addGameObj(temp);
        return temp;
		break;
	case GameObject::Tag::Npc02:
        temp = new Npc(tag, new Animation(atlasNpc02, 300), new Box(x, y, 230, 230));
        GameObjManager::instance()->addGameObj(temp);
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
    case GameObject::Tag::Enemy01:
        temp = new Enemy(tag, new Animation(atlasEnemy01, 300), new Box(x, y, 200, 200));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
    case GameObject::Tag::Enemy02:
        temp = new Enemy(tag, new Animation(atlasEnemy02, 300), new Box(x, y, 200, 200));
        GameObjManager::instance()->addGameObj(temp);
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
    case GameObject::Tag::Block01:
        temp =  new Block(tag, new Animation(atlasBlock, 1000), new Box(x, y, 7000, 1000));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
    case GameObject::Tag::Block02:
        temp =  new Block(tag, new Animation(atlasBlock, 1000), new Box(x, y, 500, 500));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
    case GameObject::Tag::Block03:
        temp = new Block(tag, new Animation(atlasBlock, 1000), new Box(x, y, 500, 500));
		temp->setExist(false);
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
    default:
        std::cout << "创建错误" << std::endl;
        break;
    }
	return nullptr;
}

DropItem* GameObjFactory::createDropItem(GameObject::Tag tag, int x, int y)
{
	DropItem* temp;
    switch (tag) {
    case GameObject::Tag::DropItem01:
		temp = new DropItem(tag, new Animation(atlasDropItem01, 500), new Box(x, y, 100, 100));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
	case GameObject::Tag::DropItem02:
		temp =  new DropItem(tag, new Animation(atlasDropItem01, 500), new Box(x, y, 100, 100));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
    case GameObject::Tag::DropItem03:
        temp =  new DropItem(tag, new Animation(atlasDropItem01, 500), new Box(x, y, 100, 100));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
        break;
	case GameObject::Tag::DropItem04:
        temp = new DropItem(tag, new Animation(atlasDropItem01, 500), new Box(x, y, 100, 100));
        GameObjManager::instance()->addGameObj(temp);
        return temp;
		break;
    default:
        std::cout << "创建错误" << std::endl;
		break;
    }
	return nullptr;
}

void GameObjFactory::createBlockRow(GameObject::Tag tag, int x, int y, int column)
{
    for(int i = 0; i < column; i++) {
        createBlock(tag, x + i * 500, y);
	}
}

void GameObjFactory::createBlockArea(GameObject::Tag tag, int x, int y, int row, int column)
{
    for(int i = 0; i < row; i++) {
		createBlockRow(tag, x, y + i * 500, column);
	}
}


