#include "GameObjFactory.h"
#include "Enemy_sub.h"

extern Atlas* atlasInitialBG;
extern Atlas* atlasTowerBG;
extern Atlas* atlasTransitionBG;
extern Atlas* atlasTigerBG;
extern Atlas* atlasCloudBG;
extern Atlas* atlasBossBG;
extern Atlas* atlasMainTower;
extern Atlas* atlasSmallTower;
extern Atlas* atlasTree;
extern Atlas* atlasWall;

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasHitBoxRight;
extern Atlas* atlasHitBoxLeft;
extern Atlas* atlasArrowRight;

extern Atlas* atlasDialogue_giveArrow;
extern Atlas* atlasDialogue_alcohol;

extern Atlas* atlasDropItem_Alcohol;
extern Atlas* atlasDropItem_Potion;
extern Atlas* atlasDropItem_Arrow;
extern Atlas* atlasDropItem_Sword;
extern Atlas* atlasDropItem_DoubleJump;

extern Atlas* atlasNpcSuShi_old;
extern Atlas* atlasNpcSuShi_young;
extern Atlas* atlasNpcOldman;

extern Atlas* atlasBlock_Grass;
extern Atlas* atlasBlock_GrassUnder;
extern Atlas* atlasBlock_IceGrass;
extern Atlas* atlasBlock_IceGrassUnder;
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
    case Tag::Npc_SuShi_Old_giveArrow:
		temp = new Npc(tag, new Animation(atlasNpcSuShi_old, 300), new Box(x, y, 230, 230));
        return temp;
		break;
	case Tag::Npc_SuShi_Old_alcohol:
        temp = new Npc(tag, new Animation(atlasNpcSuShi_old, 300), new Box(x, y, 230, 230));
		temp->setExist(false);
        return temp;
        break;
	case Tag::Npc_OldMan:
        temp = new Npc(tag, new Animation(atlasNpcOldman, 300), new Box(x, y, 230, 230));
        return temp;
        break;
	case Tag::Npc_SuShi_Young:
        temp = new Npc(tag, new Animation(atlasNpcSuShi_young, 300), new Box(x, y, 230, 230));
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
        temp = new EnemyDog(tag, new Animation(atlasEnemyDog, 300), new Box(x, y, 250, 200));
        return temp;
        break;
    case Tag::Enemy_Eagle:
        temp = new EnemyEagle(tag, new Animation(atlasEnemyEagle, 300), new Box(x, y, 250, 200));
        return temp;
        break;
    case Tag::Enemy_Tiger:
        temp = new EnemyTiger(tag, new Animation(atlasEnemyTigerIdleLeft, 300), new Box(x, y, 500, 400));
        return temp;
        break;
    case Tag::Enemy_Boss:
        temp = new EnemyBoss(tag, new Animation(atlasEnemyBossIdle, 500), new Box(x, y, 1200, 1000));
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
	int width = 150;
	int height = 150;
    switch (tag) {
    case Tag::Block_Grass:
        temp =  new Block(tag, new Animation(atlasBlock_Grass, 1000), new Box(x, y, width, height));
        return temp;
        break;
	case Tag::Block_GrassUnder:
        temp = new Block(tag, new Animation(atlasBlock_GrassUnder, 1000), new Box(x, y, width, height));
        return temp;
		break;
    case Tag::Block_IceGrass:
        temp =  new Block(tag, new Animation(atlasBlock_IceGrass, 1000), new Box(x, y, width, height));
        return temp;
        break;
	case Tag::Block_IceGrassUnder:
        temp = new Block(tag, new Animation(atlasBlock_IceGrassUnder, 1000), new Box(x, y, width, height));
        return temp;
		break;
    case Tag::Block_Ice:
        temp = new Block(tag, new Animation(atlasBlock_Ice, 1000), new Box(x, y, width, height));
        return temp;
        break;
    case Tag::Block_Cloud:
        temp = new Block(tag, new Animation(atlasBlock_Cloud, 1000), new Box(x, y, width, height));
        temp->setExist(false);
        return temp;
        break;
    case Tag::Block_Mist_SuShi_Arrow:
        temp = new Block(tag, new Animation(atlasBlock_Mist01, 1000), new Box(x, y, width, height));
        return temp;
        break;
    case Tag::Block_Mist02:
        temp = new Block(tag, new Animation(atlasBlock_Mist02, 1000), new Box(x, y, width, height));
        return temp;
        break;
    case Tag::Block_JumpPad:
        temp = new Block(tag, new Animation(atlasBlock_JumpPad, 1000), new Box(x, y, width, height));
        return temp;
		break;
	case Tag::Block_SavePoint:
        temp = new Block(tag, new Animation(atlasBlock_SavePoint, 1000), new Box(x, y, 200, 100));
		return temp;
		break;
    case Tag::Block_TeleportNext:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, width, height * 3));
        return temp;
		break;
    case Tag::Block_TeleportPrior:
        temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, width, height * 3));
		return temp;
        break;
	case Tag::Block_TeleportExtra:
		temp = new Block(tag, new Animation(atlasBlock_Teleport, 1000), new Box(x, y, width, height * 3));
		return temp;
		break;
    case Tag::Block_Air:
		temp = new Block(tag, new Animation(atlasBlock_Air, 1000), new Box(x, y, width, height));
		return temp;
		break;
    case Tag::Block_Board:
        temp = new Block(tag, new Animation(atlasBlock_Board, 1000), new Box(x, y, width, height));
        return temp;
		break;
    case Tag::Block_Dead:
        temp = new Block(tag, new Animation(atlasBlock_Dead, 1000), new Box(x, y, 200, 100));
        return temp;
		break;
    case Tag::Block_TowerMist:
		temp = new Block(tag, new Animation(atlasBlock_InitialMist, 1000), new Box(x, y, width, height));
		return temp;
		break;
    default:
        throw std::runtime_error("创建错误");
        break;
    }
	return nullptr;
}

void GameObjFactory::createBlockRowInMap(Tag tag, int x, int y, int column, std::vector<GameObject*>& dstVec)
{
    for (int i = 0; i < column; i++) {
        dstVec.push_back(createBlock(tag, x + i * 150, y));
    }
}

void GameObjFactory::createBlockAreaInMap(Tag tag, int x, int y, int row, int column, std::vector<GameObject*>& dstVec)
{
    for (int i = 0; i < row; i++) {
        createBlockRowInMap(tag, x, y + i * 150, column, dstVec);
    }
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
		temp =  new DropItem(tag, new Animation(atlasDropItem_Arrow, 500), new Box(x, y, 100, 100));
        return temp;
        break;
    case Tag::DropItem_Sword:
        temp =  new DropItem(tag, new Animation(atlasDropItem_Sword, 500), new Box(x, y, 100, 100));
        return temp;
        break;
	case Tag::DropItem_DoubleJump:
        temp = new DropItem(tag, new Animation(atlasDropItem_DoubleJump, 500), new Box(x, y, 100, 100));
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
    case Tag::Poster_BG_Initial:
        return new Poster(tag, new Animation(atlasInitialBG, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_Tower:
        return new Poster(tag, new Animation(atlasTowerBG, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_Tiger:
        return new Poster(tag, new Animation(atlasTigerBG, 1000), new Box(0, 0, width, height));
        break;
    case Tag::Poster_BG_Boss:
        return new Poster(tag, new Animation(atlasBossBG, 1000), new Box(0, 0, width, height));
        break;
	case Tag::Poster_BG_Transition:
		return new Poster(tag, new Animation(atlasTransitionBG, 1000), new Box(0, 0, width, height));
		break;
	case Tag::Poster_BG_Cloud:
		return new Poster(tag, new Animation(atlasCloudBG, 1000), new Box(0, 0, width, height));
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
    temp = new Bell(tag, new Animation(atlasBell, 500), new Box(x, y, 150, 150));
    return temp;
}

Drum* GameObjFactory::createDrum(Tag tag, int x, int y)
{
    Drum* temp;
    temp = new Drum(tag, new Animation(atlasDrum, 500), new Box(x, y, 150, 150));
    return temp;
}
