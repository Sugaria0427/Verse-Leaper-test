#include "Scene.h"

//void Scene::onEnter(){}

//void Scene::onExit() {}

void Scene::draw(SDL_Renderer* SDL_renderer) {
    drawBackground(SDL_renderer);
    drawButtonVec(SDL_renderer);
    drawGameObjectVec(SDL_renderer);
}

void Scene::drawBackground(SDL_Renderer* SDL_renderer) {
    if (0 == SDL_RenderCopy(SDL_renderer, this->getBackgroundImage()->getImgTextrue(), NULL, NULL)) {
        // 创建成功
    }
    else {
        // 创建失败
        SDL_Log("SDL_RenderCopy failed: %s", SDL_GetError());
    }
}

void Scene::drawButtonVec(SDL_Renderer* SDL_renderer)
{
    for (Button* btn : this->buttonVec) {
        btn->draw(SDL_renderer);
    }
}

void Scene::drawGameObjectVec(SDL_Renderer* SDL_renderer)
{
    for (GameObject* GameObj : this->gameObjVec) {
        GameObj->draw(SDL_renderer);
    }
}
