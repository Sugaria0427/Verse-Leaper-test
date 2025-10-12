#pragma once
#include"Entity.h"
#include"Camera.h"
#include"Timer.h"

class Player : public Entity
{
public:
    // ctor & dtor
    Player(Animation* _animation, Animation* animationHitBox, Box* _playerBox, int initHP, int initAD);
    ~Player() override {
        delete animationHitBox;
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
        CollisionManager::instance()->deleteCollisionBox(hitBox);
		CollisionManager::instance()->deleteCollisionBox(hurtBox);
    }
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void setFacingRight(bool _isFacingRight) { isFacingRight = _isFacingRight; }

    void update(int delta) override;
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
    CollisionBox* getHitBox() {
        if (hitBox) {
            return hitBox;
        }
        return nullptr;
    }
    CollisionBox* getHurtBox() {
        if (hurtBox) {
            return hurtBox;
        }
        return nullptr;
	}
    // 获取计时器
    Timer* getTimer() { return alcoholTimer; }
    // 减生命值
    void decreaseHP(int _damage);
    void draw(SDL_Renderer* SDL_renderer) override;
    Animation* getHitBoxAnimation() const {
        return animationHitBox;
    }
    void die() {
        isDead = true;
	}
private:
    bool isFacingRight = true;
    Animation* animationHitBox;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
    CollisionBox* interactBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    Timer* alcoholTimer;
    Timer* invulnerableTimer;
    bool isInvulnerable = false;
    bool isDead = false;
};