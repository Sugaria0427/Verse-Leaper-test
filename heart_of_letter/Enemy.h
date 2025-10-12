#pragma once
#include "Entity.h"
#include "GameObjectManager.h"

#include "DropItem.h"

class Enemy :
    public Entity
{
public:
    Enemy(Animation* _animation, Box* _EnemyBoxBox, int initHP);
    ~Enemy() override {
        CollisionManager::instance()->deleteCollisionBox(hurtBox);
    }
    void draw(SDL_Renderer* SDL_renderer) override;
    void update(int delta) override;
// ÉËº¦¼õÑª
    void decreaseHP(int _damage);
    int getHP() const { return HP; }
    void die();
private:
    int HP;
    bool isDead = false;
    CollisionBox* hurtBox = nullptr;
    bool isInvulnerable = false;
    Uint32 invulnerableStartTime = 0;
    const int invulnerableDuration = 300;
};
