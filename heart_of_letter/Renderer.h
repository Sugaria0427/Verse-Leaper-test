#pragma once
#include<SDL.h>
#include <vector>
#include"Image.h"
#include"Button.h"

extern SDL_Surface* surf;
extern std::vector<Button*> buttonVec;

class Renderer
{
public:
    void drawMenu();
    
private:
    void drawImage();
    void drawButton();
};

