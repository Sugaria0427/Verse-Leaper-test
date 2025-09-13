#pragma once
#include<SDL.h>
#include <vector>
#include"Image.h"
#include"Scene.h"
#include"SceneManager.h"

#include"Button.h"

extern SDL_Surface* surf;
extern SceneManager* sceneManager;
extern std::vector<Button*> buttonVec;

class Renderer
{
public:
    void draw();
    
private:
    void drawImage();
    void drawButton();
};

