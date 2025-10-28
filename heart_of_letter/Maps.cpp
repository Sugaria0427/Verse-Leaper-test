#include "Maps.h"
#include "SDL_mixer.h"
#include"GameObjFactory.h"

extern Mix_Music* music_initialBgm;
extern Mix_Music* music_tigerBgm;
extern Mix_Music* music_bossBgm;

InitialMap::InitialMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_01, 40 * 150, 12 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 10 * 150, 9 * 150),//跳板
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Dog, 13 * 150, 6 * 150),//放小怪
        //GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 38 * 150, 5 * 150)//传送
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 500, 4 * 150)//方便测试图二
    };
    GameObjFactory::instance()->createBlockAreaInMap( Tag::Block_Grass, 0, 5 * 150, 1, 10, this->gameObjVec_);    //草皮
    GameObjFactory::instance()->createBlockAreaInMap( Tag::Block_Grass, 0, 6 * 150, 5, 10, this->gameObjVec_);    //土
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 9 * 150, 1, 11, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 10 * 150, 3, 11, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 10 * 150, 10 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 12 * 150, 5 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 6 * 150, 3, 1, this->gameObjVec_);  // 空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 24 * 150, 8 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 28 * 150, 7 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 32 * 150, 6 * 150, 5, 8, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
} 
void InitialMap::onEnter() {
    MapManager::instance()->setCurrentMap("InitialMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior: 
        GameObjManager::instance()->getPlayer()->setBoxX(4000);
        GameObjManager::instance()->getPlayer()->setBoxY(200);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Null:
        break;
    default:
        throw "InitialMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
	// BGM播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_initialBgm, -1);
}
void InitialMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("InitialMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("IceMap");
        break;
    }
}
void InitialMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}

IceMap::IceMap(int width, int height) : Map(width, height) {
    /*
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_02, 10000, 5000),
        //GameObjFactory::instance()->createNpc(Tag::Npc01, 0, 7 * 150),
        GameObjFactory::instance()->createNpc(Tag::Npc01, 22 * 150, 4 * 150),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Eagle, 4000, 1500),
        GameObjFactory::instance()->createDropItem(Tag::DropItem_DoubleJump, 3600, 1500),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, 4200, 1900),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 5 * 150, 8 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 6 * 150, 8 * 150),
    };

    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 5 * 150, 1, 5, this->gameObjVec_);//草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 6 * 150, 4, 5, this->gameObjVec_);//土
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 7 * 150, 8 * 150, 1, 18, this->gameObjVec_);//草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 5 * 150, 9 * 150, 1, 20, this->gameObjVec_);//土
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 7 * 150, 5 * 150, 1, 2, this->gameObjVec_);//空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 4 * 150, 1, 1, this->gameObjVec_);//空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 10 * 150, 4 * 150, 1, 3, this->gameObjVec_);//空气墙（需要消失）
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 13 * 150, 4 * 150, 1, 1, this->gameObjVec_);//空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 14 * 150, 4 * 150, 1, 2, this->gameObjVec_);//空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 1 * 150, 3, 1, this->gameObjVec_);//空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 0 * 150, 1, 5, this->gameObjVec_);//顶部平台
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 5 * 150, 3, 1, this->gameObjVec_);//空气墙
    CollisionManager::instance()->clearCollisionBoxVec();
}
    */
    //这是云梯的设计
    /*
    this->gameObjVec_ = {
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_02, 10000, 5000),
       GameObjFactory::instance()->createNpc(Tag::Npc01, 4 * 150, 9  * 150),
       GameObjFactory::instance()->createNpc(Tag::Npc01, 26 * 150, 20 * 150),
       GameObjFactory::instance()->createEnemy(Tag::Enemy_Eagle, 4000, 1500),
       GameObjFactory::instance()->createDropItem(Tag::DropItem_DoubleJump, 3600, 1500),
       GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 6 * 150, 12 * 150),
    };
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 0, 12 * 150, 1, 3, this->gameObjVec_);//月亮下的平台
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 3 * 150, 12 * 150, 1, 3, this->gameObjVec_);//屋顶空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 9 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 10 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 14 * 150, 9 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 8 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 18 * 150, 7 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 19 * 150, 6 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 23 * 150, 5 * 150, 2, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 27 * 150, 5 * 150, 2, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 8 * 150, 13 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 14 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 12 * 150, 16 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 12 * 150, 17 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 19 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 16 * 150, 18 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 20 * 150, 21 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 21 * 150, 22 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 25 * 150, 23 * 150, 2, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 30 * 150, 22 * 150, 2, 3, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
*/
    this->gameObjVec_ = {
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_02, 10000, 5000),
       
    };
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 9 * 150, 1, 3, this->gameObjVec_);
}
void IceMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("IceMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        GameObjManager::instance()->getPlayer()->setBoxX(1500);
        GameObjManager::instance()->getPlayer()->setBoxY(200);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Next:
        GameObjManager::instance()->getPlayer()->setBoxX(200);
        GameObjManager::instance()->getPlayer()->setBoxY(200);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Extra:
        GameObjManager::instance()->getPlayer()->setBoxX(3000);
        GameObjManager::instance()->getPlayer()->setBoxY(200);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Null:
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    default:
        throw "IceMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
}
void IceMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("InitialMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("TigerMap");
        break;
    case MapManager::TeleportFlag::Extra:
        MapManager::instance()->switchMap("BossMap");
        break;
    }
}
void IceMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
}

TigerMap::TigerMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_03, 10000, 5000),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, 4200, 1900),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Tiger, 3000, 1500),
    };
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 2000, 2, 40, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
}
void TigerMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("TigerMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Next:
        GameObjManager::instance()->getPlayer()->setBoxX(3000);
        GameObjManager::instance()->getPlayer()->setBoxY(200);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    default:
        throw "InitialMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
    // BGM播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_tigerBgm, -1);
}
void TigerMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("IceMap");
        break;
    }
}
void TigerMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}

BossMap::BossMap(int width, int height) : Map(width, height)
{
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_04, 10000, 5000),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Boss, 28 * 150, 1000),
		GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 2 * 150, 13 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 8 * 150, 16 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 17 * 150, 16 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 12 * 150, 9 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 22 * 150, 13 * 150),
    };
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 16 * 150, 1, 8, this->gameObjVec_);//这是草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 17 * 150, 1, 8, this->gameObjVec_);//换成土
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 16 * 150, 1, 8, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 9 * 150, 17 * 150, 1, 8, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 18 * 150,16 * 150, 1, 10, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 18 * 150,17 * 150, 1, 10, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 3 * 150, 13 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 13 * 150, 1, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 20 * 150, 13 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 23 * 150, 13 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 18 * 150, 11 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 4 * 150, 9 * 150, 1, 8, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 15 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 19 * 150, 5 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 24 * 150, 5 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 8 * 150, 17 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 17 * 150, 17 * 150, 1, 2, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
}
void BossMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("BossMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Extra:
        GameObjManager::instance()->getPlayer()->setBoxX(0);
        GameObjManager::instance()->getPlayer()->setBoxY(1000);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    default:
        throw "InitialMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
	// BGM播放
    Mix_ResumeMusic();
	Mix_PlayMusic(music_bossBgm, -1);
}
void BossMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Extra:
        MapManager::instance()->switchMap("IceMap");
        break;
    }
}
void BossMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}