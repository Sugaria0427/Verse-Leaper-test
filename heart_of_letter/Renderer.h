#pragma once
#include<SDL.h>
#include <vector>
#include"SceneManager.h"
class Button;

class Renderer
{
public:
    Renderer();
    ~Renderer() {
        SDL_DestroyRenderer(SDL_renderer);
    }
    void draw();
    SDL_Renderer* getSDLrenderer() { return SDL_renderer; }
    
private:
    void drawImage();
    void drawButton();
    SDL_Renderer* SDL_renderer;
};

