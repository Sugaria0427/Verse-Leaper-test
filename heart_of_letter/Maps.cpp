#include "Maps.h"
#include "SDL_mixer.h"
#include"GameObjFactory.h"

extern Mix_Music* music_initialBgm;
extern Mix_Music* music_tigerBgm;
extern Mix_Music* music_bossBgm;

InitialMap::InitialMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_01, 10000, 5000),
		GameObjFactory::instance()->createPoster(Tag::Poster_mainTower, 5000, 500, 2000, 3000),
        GameObjFactory::instance()->createNpc(Tag::Npc01, 3000, 1500),
        GameObjFactory::instance()->createNpc(Tag::Npc02, 2000, 1500),
        GameObjFactory::instance()->createBlock(Tag::Block_Ice, 1000, 100),
        GameObjFactory::instance()->createBlock(Tag::Block_Mist01, 3000, 1000),
        GameObjFactory::instance()->createBlock(Tag::Block_Mist02, 2000, 1000),
		GameObjFactory::instance()->createBlock(Tag::Block_InitialMist, 1000, 1000),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Dog, 3400, 1500),
        GameObjFactory::instance()->createBlock(Tag::Block_Cloud, 3000, 1200),
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 3900, 1800),
        GameObjFactory::instance()->createBlock(Tag::Block_SavePoint, 1800, 1900),
        GameObjFactory::instance()->createBlock(Tag::Block_SavePoint, 2050, 1900),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 3600, 1900),
		GameObjFactory::instance()->createBell(Tag::Bell, 2500, 1400),
		GameObjFactory::instance()->createDrum(Tag::Drum, 2500, 1900),
		GameObjFactory::instance()->createBlock(Tag::Block_Board, 2500, 1600),
		GameObjFactory::instance()->createBlock(Tag::Block_Dead, 4200, 1600)
    };
    std::vector<std::vector<GameObject*>> objs = GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 2000, 2, 20);
    for (auto& row : objs) {
        for (auto& obj : row) {
            this->gameObjVec_.push_back(obj);
        }
    }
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
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_02, 10000, 5000),
        GameObjFactory::instance()->createNpc(Tag::Npc01, 2500, 1500),
        GameObjFactory::instance()->createNpc(Tag::Npc01, 3600, 1500),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Eagle, 4000, 1500),
        GameObjFactory::instance()->createDropItem(Tag::DropItem_DoubleJump, 3600, 1500),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, 4200, 1900)
    };
    std::vector<std::vector<GameObject*>> objs = GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Ice, 0, 2000, 2, 20);
    for (auto& row : objs) {
        for (auto& obj : row) {
            this->gameObjVec_.push_back(obj);
        }
    }
    CollisionManager::instance()->clearCollisionBoxVec();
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
    std::vector<std::vector<GameObject*>> objs = GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 2000, 2, 20);
    for(auto& row : objs) {
        for (auto& obj : row) {
            this->gameObjVec_.push_back(obj);
        }
    }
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
        GameObjFactory::instance()->createBlock(Tag::Block_Mist01, 4200, 1900),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Boss, 3000, 1000),
    };
    std::vector<std::vector<GameObject*>> objs = GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0, 2000, 2, 5);
    for (auto& row : objs) {
        for (auto& obj : row) {
            this->gameObjVec_.push_back(obj);
        }
    }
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