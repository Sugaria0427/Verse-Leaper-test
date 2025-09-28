#pragma once
#include"Drawable.h"
#include"Updatable.h"
#include"Animation.h"
#include"Box.h"
#include"Vector2.h"
#include"Camera.h"

#include"CollisionManager.h"
#include<iostream>

class GameObject :
    public Drawable, public Updatable
{
public:
    GameObject(Animation* _animation, Box* _box) :animation(_animation), box(_box) {
        // ´´½¨Åö×²Ïä
        collisionBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    }
    ~GameObject() {
        delete animation;
        delete box;
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
    }
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
    // getters&setters
    Vector2 getSpeed() const { return speed; }
    void setSpeed(double x, double y) { speed = Vector2(x, y); }
    void setSpeed(Vector2 &vec2) { speed = vec2; }
    void setSpeedX(double x) { speed.setX(x); }
    void setSpeedY(double y) { speed.setY(y); }
    void setSpeedUnit();
    Vector2 getGravity() const { return gravity; }
    void addSpeed(double x, double y) { speed += Vector2(x, y); }
    int getBoxX() { return box->getX(); }
    int getBoxY() { return box->getY(); }
    int getBoxWidth() { return box->getWidth(); }
    int getBoxHeight() { return box->getHeight(); }
    void setBoxY(int y) { box->setY(y); }
    void setBoxX(int x) { box->setX(x); }
    void setAnimationAtlas(Atlas* atlas) { this->animation->setAtlas(atlas); }

    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
protected:
    Animation* animation;
    Box* box;
    CollisionBox* collisionBox = nullptr;
    Vector2 speed = Vector2(0, 0);
    Vector2 gravity = Vector2(0, 1);
    void updatePosition();
};