#pragma once
#include "Scene.h"


class MenuScene :
    public Scene
{
public:
    MenuScene(const char* path) : Scene(path) {}
    void draw();
};

