#pragma once
#include"Image.h"

class Scene
{
public:
    // ctor & dtor
    Scene(const char* path) : backgroundImage(new Image(path)){
    }
    ~Scene() {
        delete backgroundImage;
    }
    // setters & getters
    Image* getBackgroundImage() { return backgroundImage; }

    void onEnter();
    void onExit();
    void draw();
protected:
    Image* backgroundImage;
    void drawBackground();
};

