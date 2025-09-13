#pragma once
#include"Image.h"

extern SDL_Surface* surf;

class Scene
{
public:
    // ctor & dtor
    Scene(const char* path) {
        backgroundImage = new Image(path);
    }
    ~Scene() {
        delete backgroundImage;
    }
    // setters & getters
    Image* getBackgroundImage() { return backgroundImage; }

    void onEnter();
    void onExit();
    void draw();
private:
    Image* backgroundImage;
    void drawBackground();
};

