#pragma once
#include"Entity.h"
#include"Camera.h"
#include"Timer.h"
#include"Image.h"

class Player : public Entity
{
public:
    // ctor & dtor
    Player(GameObject::Tag _tag, Animation* _animation, Animation* animationHitBox, Box* _playerBox, int initHP, int initAD);
    ~Player() override {
        delete animationHitBox;
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
        CollisionManager::instance()->deleteCollisionBox(hitBox);
		CollisionManager::instance()->deleteCollisionBox(hurtBox);
    }
    // ½Ó¿Ú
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

    void decreaseHP(int _damage);
    void alcoholImprove() {
        isAlcoholImproved = true;
        this->setAD(5);
	}
    void bowImprove() {
		isBowImproved = true;
        this->setAD(10);
    }

private:
    bool isFacingRight = true;
    bool attack = true;
    bool isInvulnerable = false;
	bool isAlcoholImproved = false;
	bool isBowImproved = false;
    Animation* animationHitBox;
    Image* alcoholImage = nullptr;
	Image* bowImage = nullptr;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
    CollisionBox* interactBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    Timer* alcoholCD;
	Timer* bowCD;
    Timer* attackCD;
    Timer* invulnerableTimer;
};