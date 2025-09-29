#pragma once
#include "GameObject.h"

class Enemy :
    public GameObject
{
public:
    Enemy(Animation* _animation, Box* _EnemyBoxBox, int initHP);
    ~Enemy() {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
        CollisionManager::instance()->deleteCollisionBox(hurtBox);
        }
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void update(int delta) override;
    int getHP() const { return HP; }
    // »ñÈ¡Åö×²Ïä
    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
    // ÉËº¦¼õÑª
    void decreaseHP(int _damage);
    void draw(SDL_Renderer* SDL_renderer) override;
    void die();
private:
    int HP;
    bool isDead = false;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    bool isInvulnerable = false;
    Uint32 invulnerableStartTime = 0;
    const int invulnerableDuration = 300;
};
