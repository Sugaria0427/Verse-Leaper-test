#pragma once
#include <SDL_mixer.h>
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
    enum class Tag
    {
        Player,
        Block01,
        Block02,
        DropItem01,
        DropItem02,
        Enemy01,
        Enemy02,
        Npc01,
        Npc02,
        Null
    };
    GameObject(GameObject::Tag tag_, Animation* _animation, Box* _box, int _HP = 0, int _AD = 0)
        :tag(tag_), animation(_animation), box(_box), HP(_HP), AD(_AD) {
    }
    virtual ~GameObject() {
        delete animation;
        delete box;
    }
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override = 0;
    // getters&setters
    Tag getTag() const { return this->tag; }

    bool getIsExist() { return this->isExist; }
    virtual void setIsExist(bool isExist_) { isExist = isExist_; }
	bool getIsDead() const { return isDead; }
	void setAlcohol(bool _Alcohol) { Alcohol = _Alcohol; } 
	bool getAlcohol() const { return Alcohol; }
	void setBow(bool _Bow) { Bow = _Bow; }
	bool getBow() const { return Bow; }

    Animation* getAnimation() const { return animation; }

    Vector2 getSpeed() const { return speed; }
    void setSpeed(double x, double y) { speed = Vector2(x, y); }
    void setSpeed(Vector2 &vec2) { speed = vec2; }
    void setSpeedX(double x) { speed.setX(x); }
    void setSpeedY(double y) { speed.setY(y); }
    void setSpeedUnit();
    void addSpeed(double x, double y) { speed += Vector2(x, y); }

    Vector2 getGravity() const { return gravity; }
    void setGravity(double x, double y) { gravity = Vector2(x, y); }

    Box* getBox() { return box; }
    int getBoxX() { return box->getX(); }
    int getBoxCenterX() { return box->getX() + box->getWidth() / 2; }
    int getBoxY() { return box->getY(); }
    int getBoxCenterY() { return box->getY() + box->getHeight() / 2; }
    int getBoxWidth() { return box->getWidth(); }
    int getBoxHeight() { return box->getHeight(); }
    void setBoxY(int y) { box->setY(y); }
    void setBoxX(int x) { box->setX(x); }

    void setAnimationAtlas(Atlas* atlas) { this->animation->setAtlas(atlas); }

    int getHP() const { return HP; }
    void setHP(int _HP) { HP = _HP; }
    int getAD() const { return AD; }
    void setAD(int _AD) { AD = _AD; }

protected:
    GameObject::Tag tag;
    bool isExist = true;
	bool isDead = false;
	bool Alcohol = false;
	bool Bow = false;
    Animation* animation;
    Box* box;
    Vector2 speed = Vector2(0, 0);
    Vector2 gravity = Vector2(0, 1);
    void updatePosition();
    int HP;
    int AD;
};