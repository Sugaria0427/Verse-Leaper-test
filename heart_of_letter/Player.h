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
    // 接口
    void update(int delta) override;
    void draw(SDL_Renderer* SDL_renderer) override;
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void setFacingRight(bool _isFacingRight) { isFacingRight = _isFacingRight; }
    bool getIsFacingRight() const { return isFacingRight; }

    void setAttack(bool attack_) { this->attack = attack_; }
    bool canAttack() const { return attack; }

    Animation* getHitBoxAnimation() const { return animationHitBox; }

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

    Timer* getAlcoholCD() { return alcoholCD; }
    Timer* getAttackCD() { return attackCD; }

    // 减生命值
    void decreaseHP(int _damage);
    void draw(SDL_Renderer* SDL_renderer) override;

    void die() {
        isDead = true;
	}
private:
    bool isFacingRight = true;
    bool attack = true;
    bool isInvulnerable = false;
    bool isDead = false;
    Animation* animationHitBox;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
    CollisionBox* interactBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    Timer* alcoholCD;
    Timer* attackCD;
    Timer* invulnerableTimer;
};