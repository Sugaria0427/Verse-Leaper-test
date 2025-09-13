#include "Scene.h"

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
    SDL_Surface* bmp_surf = backgroundImage->getSurf();
    SDL_UpperBlit(bmp_surf, NULL, surf, NULL);
}