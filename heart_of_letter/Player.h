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
    }
    // getters&setters
    void setIsExist(bool isExist_) override {
        this->isExist = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void setFacingRight(bool _isFacingRight) { isFacingRight = _isFacingRight; }
    bool getIsFacingRight() { return isFacingRight; }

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
    // 获取生命值
    int getHP() const { return HP; }
    // 设置生命值
    void setHP(int _HP) { HP = _HP; }
    // 获取计时器
    Timer* getTimer() { return alcoholTimer; }
    // 获取攻击伤害
    int getAD() const { return AD; }
    // 设置攻击伤害
    void setAD(int _AD) { AD = _AD; }
    // 减生命值
    void decreaseHP(int _damage);
    void draw(SDL_Renderer* SDL_renderer) override;
    Animation* getHitBoxAnimation() const { return animationHitBox; }
private:
    int HP;
    int AD;
    bool isFacingRight = true;
    bool isImproved = false;
    bool canAttack = true;
    Animation* animationHitBox;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
    CollisionBox* interactBox = nullptr;
    Timer* alcoholTimer;
    Timer* attackCD;
};

