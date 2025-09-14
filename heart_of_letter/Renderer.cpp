#include "Renderer.h"

extern SDL_Window* win;
extern SceneManager* sceneManager;
extern std::vector<Button*> buttonVec;

Renderer::Renderer() : SDL_renderer(nullptr) {
    SDL_renderer = SDL_CreateRenderer(win, -1, 0);
}

void Renderer::draw()
{
    sceneManager->getCurrentScene()->draw();
    drawButton();
}


void Renderer::drawImage()
{
}

void Renderer::drawButton()
{
    
}
