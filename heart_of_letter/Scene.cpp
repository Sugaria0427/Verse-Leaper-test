#include "Scene.h"

extern Renderer* renderer;

void Scene::onEnter()
{
}

void Scene::onExit()
{
}

void Scene::draw() {
    drawBackground();
}

void Scene::drawBackground() {
    SDL_RenderCopy(renderer->getSDLrenderer(), this->getBackgroundImage()->getImgTextrue(), NULL, NULL);
}