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

Atlas* atlasPlayerIdleRight;
Atlas* atlasPlayerIdleLeft;
Atlas* atlasPlayerRunRight;
Atlas* atlasPlayerRunLeft;
Atlas* atlasNpc01;
Atlas* atlasNpc02;
Atlas* atlasBlock;
Atlas* atlasBlockIce;
Atlas* atlasBlock_Mist01;
Atlas* atlasBlock_Mist02;
Atlas* atlasHitBoxRight;
Atlas* atlasHitBoxLeft;
Atlas* atlasArrowRight;
Atlas* atlasArrowLeft;
Atlas* atlasEnemy01;
Atlas* atlasEnemy02;
Atlas* atlasEnemyDead;
Atlas* atlasDropItem01;
Atlas* atlasDropItem02;
Atlas* atlasDialogue01;
Atlas* atlasDialogue02;

Mix_Music* music_gameBgm = nullptr; 
Mix_Music* music_menuBgm = nullptr;
Mix_Chunk* sound_jump = nullptr;
Mix_Chunk* sound_die = nullptr;
Mix_Chunk* sound_run_grass = nullptr;
Mix_Chunk* sound_run_wood = nullptr;
Mix_Chunk* sound_run = nullptr;
Mix_Chunk* sound_hit = nullptr;
std::vector<Mix_Chunk*> dialogueVec01;
std::vector<Mix_Chunk*> dialogueVec02;

static bool init();