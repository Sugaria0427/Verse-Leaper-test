#pragma once
#include "Scene.h"


class MenuScene :
    public Scene
{
public:
    MenuScene(Image* img) : Scene(img) {}
    void draw();
};

