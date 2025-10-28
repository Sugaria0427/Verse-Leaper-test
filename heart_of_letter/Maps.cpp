#include "Maps.h"
#include "SDL_mixer.h"
#include"GameObjFactory.h"

extern Mix_Music* music_initialBgm;
extern Mix_Music* music_tigerBgm;
extern Mix_Music* music_bossBgm;

/// InitialMap
InitialMap::InitialMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
        // 背景
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Initial, 40 * 150, 12 * 150),
        //跳板
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 3 * 150, 11 * 150),         
        GameObjFactory::instance()->createBlock(Tag::Block_JumpPad, 10 * 150, 11 * 150),
        // Next传送块
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 42 * 150, 3 * 150),    
    };
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 11 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 4 * 150, 6 * 150, 1, 6, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 11 * 150, 11 * 150, 1, 11, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 35 * 150, 5 * 150, 1, 7, this->gameObjVec_);
    // 浮空平台
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 12 * 150, 6 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 17 * 150, 7 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 22 * 150, 8 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 27 * 150, 7 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 31 * 150, 6 * 150, 1, 2, this->gameObjVec_);
    // 土壤
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 12 * 150, 1, 22, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 4 * 150, 7 * 150, 6, 6, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 35 * 150, 6 * 150, 7, 7, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
}

void InitialMap::onEnter() {
    MapManager::instance()->setCurrentMap("InitialMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家进入地图的位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        GameObjManager::instance()->getPlayer()->setBoxX(41 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(3 * 150);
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
    // 根据踩到的传送块设置Flag并切换地图
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("InitialMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("TowerMap");
        break;
    }
}
void InitialMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}


/// TowerMap
TowerMap::TowerMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tower, 10000, 5000),
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, -1 * 150, 5 * 150),    // Prior传送块
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 22 * 150, 8 * 150),     // Next传送块
    };
    // 木板
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Board, 11 * 150, 5 * 150, 1, 3, this->gameObjVec_);
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 6 * 150, 1, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 7 * 150, 9 * 150, 1, 15, this->gameObjVec_);
    // 土壤
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 7 * 150, 5, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 7 * 150, 9 * 150, 1, 15, this->gameObjVec_);
    // 跳板
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_JumpPad, 5 * 150, 9 * 150, 1, 2, this->gameObjVec_);
    // 空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 7 * 150, 6 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 9 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 14 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 10 * 150, 1 * 150, 1, 6, this->gameObjVec_);
}

void TowerMap::onEnter() {
    MapManager::instance()->setCurrentMap("TowerMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        GameObjManager::instance()->getPlayer()->setBoxX(21 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(7 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Next:
        GameObjManager::instance()->getPlayer()->setBoxX(0 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(4 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Null:
        break;
    default:
        throw "TowerMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
    // BGM播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_initialBgm, -1);
}

void TowerMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("InitialMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("TransitionMap");
        break;
    }
}

void TowerMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
    Mix_HaltMusic(); // 停止BGM播放
}

/// TransitionMap
TransitionMap::TransitionMap(int width, int height) : Map(width, height) {
    /*
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tower, 10000, 5000),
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
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tower, 10000, 5000),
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
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tower, 46 * 150, 19 * 150),
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportExtra, 46 * 150, 12 * 150),
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, -1 * 150, 17 * 150),
    };
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 18 * 150, 1, 6, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 8 * 150, 17 * 150, 1, 12, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 21 * 150, 16 * 150, 1, 11, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 33 * 150, 16 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 36 * 150, 15 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 43 * 150, 13 * 150, 1, 3, this->gameObjVec_);
    // 土壤
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 19 * 150, 1, 6, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 8 * 150, 18 * 150, 2, 12, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 21 * 150, 17 * 150, 3, 11, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 36 * 150, 15 * 150, 4, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 43 * 150, 14 * 150, 6, 3, this->gameObjVec_);
    // 云
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 21 * 150, 12 * 150, 1, 3, this->gameObjVec_);
    // 天空上的：草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 14 * 150, 11 * 150, 1, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 10 * 150, 7 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 6 * 150, 1, 8, this->gameObjVec_);
}

void TransitionMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("TransitionMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:   
        // 从CloudMap传送过来
        GameObjManager::instance()->getPlayer()->setBoxX(0 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(4 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Next:
        // 从TowerMap传送过来
        GameObjManager::instance()->getPlayer()->setBoxX(0 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(16 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Extra:
        // 从TigerMap传送过来
        GameObjManager::instance()->getPlayer()->setBoxX(45 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(11 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Null:
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    default:
        throw "TransitionMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
}

void TransitionMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("TowerMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("CloudMap");
        break;
    case MapManager::TeleportFlag::Extra:
        MapManager::instance()->switchMap("TigerMap");
        break;
    }
}

void TransitionMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
}


/// TigerMap
TigerMap::TigerMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tiger, 22 * 150, 7 * 150),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Tiger, 14 * 150, 2 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportExtra, -1 * 150, 2 * 150),
    };
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 5 * 150, 1, 20, this->gameObjVec_);
    // 土壤
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 6 * 150, 1, 20, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 20 * 150, 0 * 150, 7, 2, this->gameObjVec_);

    CollisionManager::instance()->clearCollisionBoxVec();
}

void TigerMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("TigerMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Extra:
        GameObjManager::instance()->getPlayer()->setBoxX(0 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(3 * 150);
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
    case MapManager::TeleportFlag::Extra:
        MapManager::instance()->switchMap("TransitionMap");
        break;
    }
}

void TigerMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}

/// CloudMap
CloudMap::CloudMap(int width, int height) : Map(width, height) {
    this->gameObjVec_ = {
       GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Tower, 37 * 150, 23 * 150),
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportNext, 37 * 150, 1 * 150),      // Next传送块
       GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, 37 * 150, 19 * 150),    // Prior传送块
    };
    // 空气墙
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Air, 4 * 150, 9 * 150, 1, 4, this->gameObjVec_);
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 34 * 150, 21 * 150, 2, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 34 * 150, 4 * 150, 2, 3, this->gameObjVec_);
    // 云：第一层
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 29 * 150, 20 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 29 * 150, 19 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 24 * 150, 18 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 23 * 150, 17 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 19 * 150, 16 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 20 * 150, 15 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 16 * 150, 14 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 16 * 150, 13 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 12 * 150, 12 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 11 * 150, 11 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 9 * 150, 10 * 150, 1, 1, this->gameObjVec_);
    // 云：第二层
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 11 * 150, 5 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 13 * 150, 6 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 17 * 150, 6 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 16 * 150, 7 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 20 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 21 * 150, 4 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 25 * 150, 5 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 27 * 150, 4 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 30 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 30 * 150, 6 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 30 * 150, 7 * 150, 1, 1, this->gameObjVec_);
}

void CloudMap::onEnter() {
    MapManager::instance()->setCurrentMap("CloudMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        GameObjManager::instance()->getPlayer()->setBoxX(36 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(2 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Next:
        GameObjManager::instance()->getPlayer()->setBoxX(36 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(19 * 150);
        GameObjManager::instance()->getPlayer()->setSpeed(0, 0);
        break;
    case MapManager::TeleportFlag::Null:
        break;
    default:
        throw "CloudMap::onEnter: Unknown Flag";
        break;
    }
    MapManager::instance()->setTeleportFlag(MapManager::TeleportFlag::Null);
    // BGM播放
    Mix_ResumeMusic();
    Mix_PlayMusic(music_initialBgm, -1);
}

void CloudMap::onUpdate(int delta) {
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("TransitionMap");
        break;
    case MapManager::TeleportFlag::Next:
        MapManager::instance()->switchMap("BossMap");
        break;
    }
}

void CloudMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
    Mix_HaltMusic(); // 停止BGM播放
}

/// BossMap
BossMap::BossMap(int width, int height) : Map(width, height)
{
    this->gameObjVec_ = {
        GameObjFactory::instance()->createPosterBG(Tag::Poster_BG_Boss, 10000, 5000),
        GameObjFactory::instance()->createEnemy(Tag::Enemy_Boss, 28 * 150, 12 * 150),
        GameObjFactory::instance()->createBlock(Tag::Block_TeleportPrior, -1 * 150, 16 * 150),
    };
    // 草皮
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 19 * 150, 1, 9, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 10 * 150, 19 * 150, 1, 8, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 20 * 150, 19 * 150, 1, 8, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 3 * 150, 15 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 21 * 150, 15 * 150, 1, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 4 * 150, 10 * 150, 1, 8, this->gameObjVec_);
    // 土壤
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Grass, 0 * 150, 20 * 150, 1, 28, this->gameObjVec_);
    // 云
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 12 * 150, 15 * 150, 1, 5, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 15 * 150, 11 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 17 * 150, 12 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 19 * 150, 13 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 15 * 150, 5 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 19 * 150, 5 * 150, 1, 3, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 21 * 150, 6 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 24 * 150, 5 * 150, 1, 4, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 26 * 150, 6 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_Cloud, 27 * 150, 7 * 150, 1, 1, this->gameObjVec_);
    // 跳跃板
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_JumpPad, 8 * 150, 19 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_JumpPad, 18 * 150, 19 * 150, 1, 2, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_JumpPad, 2 * 150, 15 * 150, 1, 1, this->gameObjVec_);
    GameObjFactory::instance()->createBlockAreaInMap(Tag::Block_JumpPad, 12 * 150, 10 * 150, 1, 1, this->gameObjVec_);
    CollisionManager::instance()->clearCollisionBoxVec();
}

void BossMap::onEnter() {
    // 切换游戏对象管理器中的对象列表为当前地图的对象列表
    MapManager::instance()->setCurrentMap("BossMap");
    GameObjManager::instance()->switchObjVec();
    // 根据传入的Flag设置玩家位置
    switch (MapManager::instance()->getTeleportFlag()) {
    case MapManager::TeleportFlag::Next:
        GameObjManager::instance()->getPlayer()->setBoxX(0 * 150);
        GameObjManager::instance()->getPlayer()->setBoxY(17 * 150);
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
    case MapManager::TeleportFlag::Prior:
        MapManager::instance()->switchMap("CloudMap");
        break;
    }
}

void BossMap::onExit() {
    Mix_HaltChannel(-1); // 停止所有音效播放
	Mix_HaltMusic(); // 停止BGM播放
}


