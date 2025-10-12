#pragma once
#include "Entity.h"
#include "GameObjectManager.h"
#include"Timer.h"

#include "DropItem.h"

class Enemy :
    public Entity
{
public:
    Enemy(GameObject::Tag _tag, Animation* _animation, Box* _EnemyBoxBox, int initHP, int initAD);
    ~Enemy() override {
        CollisionManager::instance()->deleteCollisionBox(hurtBox);
    }
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
// ÉËº¦¼õÑª
    void decreaseHP(int _damage);
    void die();
private:
    bool isDead = false;
    CollisionBox* hurtBox = nullptr;
    Timer* invulnerableTimer;
    bool isInvulnerable = false;
};
