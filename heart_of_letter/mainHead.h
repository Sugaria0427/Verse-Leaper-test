#pragma once
#include<SDL.h>
#include<SDL_mixer.h>
#include<iostream>
#include<vector>
#include"Renderer.h"
#include"SceneManager.h"
#include"MenuScene.h"
#include"GameScene.h"
#include"OptionScene.h"
#include"Button.h"
#include"MouseInput.h"
#include"Atlas.h"
#include"Player.h"
#include"Npc.h"
#include"Camera.h"
#undef main

#define WIDTH 1280
#define HEIGHT 720
#define FR 50
#define FT 1000 / FR

SDL_Window* win;
SDL_Renderer* SDL_renderer;
Renderer* renderer;
SceneManager* sceneManager;
Scene* menuScene;
Scene* gameScene;
Scene* optionScene;
bool running = true;
Camera* camera;

Atlas* atlasInitialBG;
Atlas* atlasTowerBG;
Atlas* atlasTransitionBG;
Atlas* atlasTigerBG;
Atlas* atlasCloudBG;
Atlas* atlasBossBG;
Atlas* atlasMainTower;
Atlas* atlasSmallTower;
Atlas* atlasTree;
Atlas* atlasWall;

Atlas* atlasPlayerIdleRight;
Atlas* atlasPlayerIdleLeft;
Atlas* atlasPlayerRunRight;
Atlas* atlasPlayerRunLeft;
Atlas* atlasPlayerUseArrowRight;
Atlas* atlasPlayerUseArrowLeft;

Atlas* atlasNpcSuShi_old;
Atlas* atlasNpcSuShi_young;
Atlas* atlasNpcOldman;
Atlas* atlasBlock_Grass;
Atlas* atlasBlock_GrassUnder;
Atlas* atlasBlock_IceGrass;
Atlas* atlasBlock_IceGrassUnder;
Atlas* atlasBlock_Ice;
Atlas* atlasBlock_Cloud;
Atlas* atlasBlock_JumpPad;
Atlas* atlasBlock_SavePoint;
Atlas* atlasBlock_Teleport;
Atlas* atlasBlock_Mist01;
Atlas* atlasBlock_Air;
Atlas* atlasBlock_Board;
Atlas* atlasBlock_Dead;

Atlas* atlasHitBoxRight;
Atlas* atlasHitBoxLeft;
Atlas* atlasArrowRight;
Atlas* atlasArrowLeft;
Atlas* atlasBell;
Atlas* atlasDrum;

Atlas* atlasEnemyDog;
Atlas* atlasEnemyDogRunRight;
Atlas* atlasEnemyDogRunLeft;
Atlas* atlasEnemyDogDead;

Atlas* atlasEnemyEagle;
Atlas* atlasEnemyEagleFlyRight;
Atlas* atlasEnemyEagleFlyLeft;
Atlas* atlasEnemyEagleDead;
Atlas* atlasEnemyDead;

Atlas* atlasEnemyTigerIdleRight;
Atlas* atlasEnemyTigerIdleLeft;
Atlas* atlasEnemyTigerMoveRight;
Atlas* atlasEnemyTigerMoveLeft;
Atlas* atlasEnemyTigerRetreatRight;
Atlas* atlasEnemyTigerRetreatLeft;
Atlas* atlasEnemyTigerAttackRight;
Atlas* atlasEnemyTigerAttackLeft;
Atlas* atlasEnemyTigerBiteBoxRight;
Atlas* atlasEnemyTigerBiteBoxLeft;
Atlas* atlasEnemyTigerJumpRight;
Atlas* atlasEnemyTigerJumpLeft;
Atlas* atlasEnemyTigerDead;

Atlas* atlasEnemyBossIdle;
Atlas* atlasEnemyBossLaser;
Atlas* atlasEnemyBossBarrage;
Atlas* atlasEnemyBossWeak;
Atlas* atlasLaser;
Atlas* atlasBarrage;

Atlas* atlasDropItem_Alcohol;
Atlas* atlasDropItem_Arrow;
Atlas* atlasDropItem_Sword;
Atlas* atlasDropItem_DoubleJump;
Atlas* atlasDropItem_Potion;

Atlas* atlasDialogue_giveArrow;
Atlas* atlasDialogue_alcohol;
Atlas* atlasDialogue_OldMan;
Atlas* atlasDialogue_Young;

Mix_Music* music_menuBgm = nullptr;
Mix_Music* music_initialBgm = nullptr;
Mix_Music* music_tigerBgm = nullptr;
Mix_Music* music_bossBgm = nullptr;

Mix_Chunk* sound_jump = nullptr;
Mix_Chunk* sound_jump_normal = nullptr;
Mix_Chunk* sound_jumpPad = nullptr;
Mix_Chunk* sound_run_grass = nullptr;
Mix_Chunk* sound_run_ice = nullptr;
Mix_Chunk* sound_run_cloud = nullptr;
Mix_Chunk* sound_run = nullptr;
Mix_Chunk* sound_hit = nullptr;
Mix_Chunk* sound_button = nullptr;
Mix_Chunk* sound_grunt = nullptr;
Mix_Chunk* sound_arrow = nullptr;
Mix_Chunk* sound_bell = nullptr;
Mix_Chunk* sound_board = nullptr;

Mix_Chunk* sound_die = nullptr;
Mix_Chunk* sound_dogRun = nullptr;
Mix_Chunk* sound_dogChase = nullptr;
Mix_Chunk* sound_dogGoback = nullptr;
Mix_Chunk* sound_eagleFly = nullptr;
Mix_Chunk* sound_eagleHawk = nullptr;
Mix_Chunk* sound_tigerRun = nullptr;
Mix_Chunk* sound_tigerAttack = nullptr;
Mix_Chunk* sound_tigerJump = nullptr;
Mix_Chunk* sound_bossLasser = nullptr;
Mix_Chunk* sound_bossMove = nullptr;
Mix_Chunk* sound_bossFire = nullptr;
Mix_Chunk* sound_bossWeak = nullptr;
Mix_Chunk* sound_bossBarrage = nullptr;

std::vector<Mix_Chunk*> dialogueVec_giveArrow;
std::vector<Mix_Chunk*> dialogueVec_alcohol;
std::vector<Mix_Chunk*> dialogueVec_OldMan;
std::vector<Mix_Chunk*> dialogueVec_Young;

static bool init();