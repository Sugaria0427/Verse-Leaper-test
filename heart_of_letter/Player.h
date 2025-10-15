#pragma once
#include"Entity.h"
#include"Camera.h"
#include"Timer.h"
#include"Image.h"

class Player : public Entity
{
public:
    // ctor & dtor
    Player(GameObject::Tag _tag, Animation* _animation, Animation* swordAnimation_, Animation * arrowAnimation_, Box* _playerBox, int initHP, int initAD);
    ~Player() override {
        delete swordAnimation;
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
        CollisionManager::instance()->deleteCollisionBox(hitBox);
		CollisionManager::instance()->deleteCollisionBox(hurtBox);
    }
    // ½Ó¿Ú
    void update(int delta) override;
    void draw(SDL_Renderer* SDL_renderer) override;
    // getters&setters
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    void setFacingRight(bool _isFacingRight) { isFacingRight = _isFacingRight; }
    bool getIsFacingRight() const { return isFacingRight; }

    bool isUsingAlcohol() const { return isUsingAlcohol_; }
    void setUsingAlcohol(bool isUsingAlcohol) { this->isUsingAlcohol_ = isUsingAlcohol; }
    bool isUsingArrow() const { return isUsingArrow_; }
    void setUsingArrow(bool isUsingArrow) { this->isUsingArrow_ = isUsingArrow; }
    bool isUsingSword() const { return isUsingSword_; }
    void setUsingSword(bool isUsingSword) { this->isUsingSword_ = isUsingSword; }

    Animation* getHitBoxAnimation() const { return swordAnimation; }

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

    Timer* getAlcoholCD() { return alcoholDur; }
    Timer* getAttackCD() { return attackCD; }

    void decreaseHP(int _damage);
    void alcoholImprove();
    void bowImprove();
    void drawSkill(int x, int y, int width, int height, SDL_Renderer* renderer, Image* image, const char* path);
    void drawSkillcd(int x, int y, int width, int height, Timer* timer, SDL_Renderer* renderer);

private:
    bool isFacingRight = true;
    bool isInvulnerable = false;
	bool isUsingAlcohol_ = false;
	bool isUsingArrow_ = false;
    bool isUsingSword_ = false;
    bool alcoholCool = false;
    bool bowCool = false;
    Animation* swordAnimation;
    Animation* arrowAnimation;
    Image* alcoholImage = nullptr;
	Image* bowImage = nullptr;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
    CollisionBox* arrowBox_enemy = nullptr;
    CollisionBox* arrowBox_block = nullptr;
    CollisionBox* interactBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    Timer* alcoholDur;
	Timer* bowDur;
	Timer* alcoholCD;
	Timer* bowCD;
    Timer* attackCD;
    Timer* invulnerableTimer;
};