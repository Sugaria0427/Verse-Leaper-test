#pragma once
#include"Drawable.h"
#include"Updatable.h"
#include"Animation.h"
#include"Box.h"
#include"Vector2.h"
#include"Camera.h"
class GameObject :
    public Drawable, public Updatable
{
public:
    GameObject(Animation* _animation, Box* _box) :animation(_animation), box(_box) {}
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
    // getters&setters
    Vector2 getSpeed() const { return speed; }
    void setSpeed(double x, double y) { speed = Vector2(x, y); }
    void setSpeedX(double x) { speed.setX(x); }
    void setSpeedY(double y) { speed.setY(y); }
    void setSpeedUnit();
    Vector2 getGravity() const { return gravity; }
    void addSpeed(double x, double y) { speed += Vector2(x, y); }
    int getBoxX() { return box->getX(); }
    int getBoxY() { return box->getY(); }
    void setBoxY(int y) { box->setY(y); }
    void animationFlip();
    bool isAnimationFlip() { return animation->isFlip(); }
    void setAnimationIdle() { animation->setIdle(); }
    void setAnimationLeft() { animation->setLeft(); }
    void setAnimationRight() { animation->setRight(); }

private:
    Animation* animation;
    Box* box;
    Vector2 speed = Vector2(0, 0);
    Vector2 gravity = Vector2(0, 1);
    void updatePosition();
};