#include "GameObjFactory.h"
#include "Enemy_sub.h"

extern Atlas* atlasBG01;
extern Atlas* atlasBG02;
extern Atlas* atlasBG03;
extern Atlas* atlasBG04;
extern Atlas* atlasMainTower;
extern Atlas* atlasSmallTower;
extern Atlas* atlasTree;
extern Atlas* atlasWall;

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;

extern Atlas* atlasDialogue01;
extern Atlas* atlasDialogue02;

extern Atlas* atlasDropItem_Alcohol;
extern Atlas* atlasDropItem_Potion;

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
extern Atlas* atlasBlock_Air;
extern Atlas* atlasBlock_Board;
extern Atlas* atlasBlock_Dead;
extern Atlas* atlasBlock_InitialMist;

extern Atlas* atlasEnemyDog;
extern Atlas* atlasEnemyEagle;
extern Atlas* atlasEnemyTigerIdleLeft;
extern Atlas* atlasEnemyBossIdle;

extern Atlas* atlasBell;
extern Atlas* atlasDrum;

GameObjFactory* GameObjFactory::gameObjFactory = nullptr;

GameObjFactory* GameObjFactory::instance() {
    if (!gameObjFactory) {
        gameObjFactory = new GameObjFactory();
    }
    return gameObjFactory;
}

Npc* GameObjFactory::createNpc(Tag tag, int x, int y)
{
    Npc* temp;
    switch(tag) {
    case Tag::Npc01:
		temp = new Npc(tag, new Animation(atlasNpc01, 300), new Box(x, y, 230, 230));
        return temp;
		break;
	case Tag::Npc02:
        temp = new Npc(tag, new Animation(atlasNpc02, 300), new Box(x, y, 230, 230));
        return temp;
        break;
    default:
        throw std::runtime_error("创建错误");
        break;
    }
	return nullptr;
}

Enemy* GameObjFactory::createEnemy(Tag tag, int x, int y)
{
	Enemy* temp;
    switch(tag) {
    case Tag::Enemy_Dog:
        temp = new EnemyDog(tag, new Animation(atlasEnemyDog, 300), new Box(x, y, 200, 200));
        return temp;
        break;
    case Tag::Enemy_Eagle:
        temp = new EnemyEagle(tag, new Animation(atlasEnemyEagle, 300), new Box(x, y, 200, 200));
        return temp;
        break;
    case Tag::Enemy_Tiger:
        temp = new EnemyTiger(tag, new Animation(atlasEnemyTigerIdleLeft, 300), new Box(x, y, 400, 400));
        return temp;
        break;
    case Tag::Enemy_Boss:
        temp = new EnemyBoss(tag, new Animation(atlasEnemyBossIdle, 500), new Box(x, y, 1000, 1000));
        return temp;
        break;
    default:
        throw std::runtime_error("创建错误");
        break;
    }
	return nullptr;
}

Block* GameObjFactory::createBlock(Tag tag, int x, int y)
{
	Block* temp;
    switch (tag) {
    case Tag::Block_Grass:
        temp =  new Block(tag, new Animation(atlasBlock_Grass, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case Tag::Block_Ice:
        temp =  new Block(tag, new Animation(atlasBlock_Ice, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case Tag::Block_Cloud:
        temp = new Block(tag, new Animation(atlasBlock_Cloud, 1000), new Box(x, y, 500, 500));
		temp->setExist(false);
        return temp;
        break;
    case Tag::Block_Mist01:
        temp = new Block(tag, new Animation(atlasBlock_Mist01, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
    case Tag::Block_Mist02:
        temp = new Block(tag, new Animation(atlasBlock_Mist02, 1000), new Box(x, y, 500, 500));
        return temp;
        break;
	case Tag::Block_JumpPad:
        temp = new Block(tag, new Animation(atlasBlock_JumpPad, 1000), new Box(x, y, 500, 200));
        return temp;
		break;
	case Tag::Block_SavePoint:
        temp = new Block(tag, new Animation(atlasBlock_SavePoint, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    case Tag::Block_TeleportNext:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, 200, 100));
        return temp;
		break;
    case Tag::Block_TeleportPrior:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, 200, 100));
		return temp;
        break;
	case Tag::Block_TeleportExtra:
		temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    case Tag::Block_Air:
		temp = new Block(tag, new Animation(atlasBlock_Air, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    case Tag::Block_Board:
        temp = new Block(tag, new Animation(atlasBlock_Board, 1000), new Box(x, y, 200, 100));
        return temp;
		break;
    case Tag::Block_Dead:
        temp = new Block(tag, new Animation(atlasBlock_Dead, 1000), new Box(x, y, 200, 100));
        return temp;
		break;
    case Tag::Block_InitialMist:
		temp = new Block(tag, new Animation(atlasBlock_InitialMist, 1000), new Box(x, y, 500, 500));
		return temp;
		break;
    default:
        throw std::runtime_error("创建错误");
        break;
    }
	return nullptr;
}

std::vector<GameObject*> GameObjFactory::createBlockRowInMap(Tag tag, int x, int y, int column)
{
    std::vector<GameObject*> tempVec;
    for (int i = 0; i < column; i++) {
        tempVec.push_back(createBlock(tag, x + i * 500, y));
    }
    return tempVec;
}

std::vector<std::vector<GameObject*>> GameObjFactory::createBlockAreaInMap(Tag tag, int x, int y, int row, int column)
{
    std::vector<GameObject*> tempVec;
    std::vector<std::vector<GameObject*>> tempVec2d;
    for (int i = 0; i < row; i++) {
        tempVec = createBlockRowInMap(tag, x, y + i * 500, column);
        tempVec2d.push_back(tempVec);
    }
    return tempVec2d;
}

DropItem* GameObjFactory::createDropItem(Tag tag, int x, int y)
{
	DropItem* temp;
    switch (tag) {
    case Tag::DropItem_Alcohol:
		temp = new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
	case Tag::DropItem_Arrow:
		temp =  new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
    case Tag::DropItem_Sword:
        temp =  new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
        break;
	case Tag::DropItem_DoubleJump:
        temp = new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
        return temp;
		break;
    case Tag::DropItem_Tiger:
        temp = new DropItem(tag, new Animation(atlasDropItem_Alcohol, 500), new Box(x, y, 100, 100));
		return temp;
		break;
    case Tag::DropItem_Potion:
		temp = new DropItem(tag, new Animation(atlasDropItem_Potion, 500), new Box(x, y, 100, 100));
		return temp;
		break;
    default:
        throw std::runtime_error("创建错误");
		break;
    }
	return nullptr;
}

GameObject* GameObjFactory::createPosterBG(Tag tag, int width, int height)
{
    switch (tag) {
    case Tag::Poster_BG_01:
        return new Poster(tag, new Animation(atlasBG01, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_02:
        return new Poster(tag, new Animation(atlasBG02, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_03:
        return new Poster(tag, new Animation(atlasBG03, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_04:
        return new Poster(tag, new Animation(atlasBG04, 1000), new Box(0, 0, width, height));
        break;
    default:
        throw std::runtime_error("创建错误");
        break;
    };
}

GameObject* GameObjFactory::createPoster(Tag tag, int x, int y, int width, int height)
{
    switch (tag){
    case Tag::Poster_mainTower:
        return new Poster(tag, new Animation(atlasMainTower, 1000), new Box(x, y, width, height));
		break;
    case Tag::Poster_smallTower:
		return new Poster(tag, new Animation(atlasSmallTower, 1000), new Box(x, y, width, height));
		break;
	case Tag::Poster_tree:
		return new Poster(tag, new Animation(atlasTree, 1000), new Box(x, y, width, height));
		break;
	case Tag::Poster_wall:
		return new Poster(tag, new Animation(atlasWall, 1000), new Box(x, y, width, height));
		break;
    default:
        throw std::runtime_error("创建错误");
		break;
    }
}

Bell* GameObjFactory::createBell(Tag tag, int x, int y)
{
    Bell* temp;
    temp = new Bell(tag, new Animation(atlasBell, 500), new Box(x, y, 100, 100));
    return temp;
}

Drum* GameObjFactory::createDrum(Tag tag, int x, int y)
{
    Drum* temp;
    temp = new Drum(tag, new Animation(atlasDrum, 500), new Box(x, y, 100, 100));
    return temp;
}
