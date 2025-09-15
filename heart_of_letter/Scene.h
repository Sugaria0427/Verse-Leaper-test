#pragma once
#include<SDL.h>
#include"Drawable.h"
#include"Image.h"

class Scene : public Drawable
{
public:
    // ctor & dtor
    Scene(Image* img) : backgroundImage(img){
    }
    ~Scene() {
        delete backgroundImage;
        backgroundImage = nullptr;
    }
    // setters & getters
    Image* getBackgroundImage() { return backgroundImage; }

    void onEnter();
    void onExit();
    void draw(SDL_Renderer* SDL_renderer) override;
protected:
    Image* backgroundImage;
    void drawBackground(SDL_Renderer* SDL_renderer);
};

