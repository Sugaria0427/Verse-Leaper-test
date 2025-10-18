#pragma once
#include "Entity.h"
#include "GameObjectManager.h"
#include"Timer.h"
#include "DropItem.h"

class Enemy :
    public Entity
{
public:
    // ctor&dtor
    Enemy(GameObject::Tag _tag, Animation* _animation, Box* _EnemyBoxBox);
    Enemy(const Enemy& enemy);
    ~Enemy() override {}
    GameObject* clone() override { return new Enemy(*this); }
    void beDeleted() override { delete this; }
    // ½Ó¿Ú
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
    // ÉËº¦¼õÑª
    void decreaseHP(int _damage) override;
    void die() override;

    void initEnemy(GameObject::Tag _tag);
private:
    CollisionBox* hurtBox = nullptr;
    Timer* invincibleDur;
    bool isInvincible = false;
};
