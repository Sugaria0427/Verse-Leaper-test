#pragma once
#include<SDL.h>
#include"Drawable.h"
#include"Image.h"
#include"Button.h"
#include"GameObject.h"
#include<vector>

class Scene : public Drawable
{
public:
    // ctor & dtor
    Scene(Image* backgroundImage, std::vector<Button*> &btnVec, std::vector<GameObject*> &gameObjVec) 
        : backgroundImage(backgroundImage), buttonVec(btnVec), gameObjVec(gameObjVec){}
    ~Scene() {
        delete backgroundImage;
        backgroundImage = nullptr;
        for (Button* btn : buttonVec) {
            delete btn;
            btn = nullptr;
        }
        buttonVec.clear();
    }
    // setters & getters
    Image* getBackgroundImage() { return backgroundImage; }

    void onEnter();
    void onExit();
    void draw(SDL_Renderer* SDL_renderer) override;
    virtual void handleEvent(SDL_Event &event) = 0;
    virtual void handleState(MouseInput &msInput) = 0;
protected:
    Image* backgroundImage;
    std::vector<Button*> buttonVec;
    std::vector<GameObject*> gameObjVec;
    void drawBackground(SDL_Renderer* SDL_renderer);
    void drawButtonVec(SDL_Renderer* SDL_renderer);
    void drawGameObjectVec(SDL_Renderer* SDL_renderer);
};

