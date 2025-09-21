#pragma once
#include<SDL.h>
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

Atlas* atlasCharacter_idle;
Atlas* atlasCharacter_right;
Atlas* atlasCharacter_left;
Atlas* atlasNpc;

static bool init();