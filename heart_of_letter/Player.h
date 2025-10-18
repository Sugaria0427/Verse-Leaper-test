#pragma once
#include"GameObjectManager.h"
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
        delete swordAnimation_;
    }
    GameObject* clone() override { return nullptr; }
    void beDeleted() override { delete this; }
    void initPlayerCtor() override;
    // ½Ó¿Ú
    void update(int delta) override;
    void draw(SDL_Renderer* SDL_renderer) override;
    // getters&setters
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        collisionBox->setCollidable(isExist_);
    }

	bool willTeleport() const { return willTeleport_; }
	void setWillTeleport(bool willTeleport) { willTeleport_ = willTeleport; }

    bool getIsFacingRight() const { return isFacingRight; }
    void setFacingRight(bool _isFacingRight) { isFacingRight = _isFacingRight; }

    bool isUsingAlcohol() const { return isUsingAlcohol_; }
    void setUsingAlcohol(bool isUsingAlcohol) { this->isUsingAlcohol_ = isUsingAlcohol; }
    bool isUsingArrow() const { return isUsingArrow_; }
    void setUsingArrow(bool isUsingArrow) { this->isUsingArrow_ = isUsingArrow; }
    bool isUsingSword() const { return isUsingSword_; }
    void setUsingSword(bool isUsingSword) { this->isUsingSword_ = isUsingSword; }
	void setCanDoubleJump(bool canDoubleJump) { this->canDoubleJump_ = canDoubleJump; }
	bool canDoubleJump() const { return canDoubleJump_; }

    Animation* getSwordAnimation() const { return swordAnimation_; }
    Animation* getArrowAnimation() const { return arrowAnimation_; }

    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
    CollisionBox* getSwordBox() {
        if (swordBox) {
            return swordBox;
        }
        return nullptr;
    }
    CollisionBox* getArrowBox_block() {
        if (arrowBox_block) {
            return arrowBox_block;
        }
        return nullptr;
    }
    CollisionBox* getArrowBox_enemy() {
        if (arrowBox_enemy) {
            return arrowBox_enemy;
        }
        return nullptr;
    }
    void setArrowBoxExist(bool isExist) {
        this->arrowBox_enemy->setCollidable(isExist);
        this->arrowBox_block->setCollidable(isExist);
    }
    void setSwordBoxExist(bool isExist) {
        this->swordBox->setCollidable(isExist);
    }

    void setArrowSpeed(Vector2 speed_) {
        this->arrowBox_enemy->speed = speed_;
        this->arrowBox_block->speed = speed_;
    }

    CollisionBox* getHurtBox() {
        if (hurtBox) {
            return hurtBox;
        }
        return nullptr;
	}

    Timer* getAlcoholCD() { return alcoholDur; }
    Timer* getAttackCD() { return swordCD; }

    void decreaseHP(int _damage);
    void useSword();
    void useAlcohol();
    void useArrow();
    void drawSkill(int x, int y, int width, int height, SDL_Renderer* renderer, Image* image, const char* path);
    void drawSkillcd(int x, int y, int width, int height, Timer* timer, SDL_Renderer* renderer);

private:
	bool willTeleport_ = false;
    bool hasInited_ = false;
    bool isFacingRight = true;
    bool isInvincible = false;
	bool isUsingAlcohol_ = false;
	bool isUsingArrow_ = false;
    bool isUsingSword_ = false;
    bool isInAlcoholCD = false;
    bool isInArrowCD = false;
	bool canDoubleJump_ = false;
    Animation* swordAnimation_;
    Animation* arrowAnimation_;
    Image* alcoholImage = nullptr;
	Image* bowImage = nullptr;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* swordBox = nullptr;
    CollisionBox* arrowBox_enemy = nullptr;
    CollisionBox* arrowBox_block = nullptr;
    CollisionBox* interactBox = nullptr;
    CollisionBox* hurtBox = nullptr;
    Timer* alcoholDur;
	Timer* arrowDur;
	Timer* alcoholCD;
	Timer* arrowCD;
    Timer* swordCD;
    Timer* invincibleDur;
};