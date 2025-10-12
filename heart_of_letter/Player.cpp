#include "Player.h"

extern Camera* camera;

Player::Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP, int initAD)
    : Entity(_animation, _playerBox, initHP, initAD), animationHitBox(animationHurtBox){
    invulnerableTimer = new Timer();
    this->invulnerableTimer->setWaitTime(500);
    this->invulnerableTimer->setOneShot(false);
    this->invulnerableTimer->setCallback(
        [this]()
        {
            isInvulnerable = false;
        }
    );
    alcoholTimer = new Timer();
    this->alcoholTimer->setWaitTime(5000);
    this->alcoholTimer->setOneShot(false);
    this->alcoholTimer->setCallback([this]()
        {
            isImproved = false;
            this->setAD(1);
        });
    //剑气碰撞箱
    hitBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
    this->hitBox->setLayerDst(CollisionBox::Layer::HurtBox);
    hitBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "剑气碰撞了Enemy" << std::endl;
        }
    );
    this->hitBox->setCollidable(false);
    //互动碰撞箱
    interactBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->interactBox->setLayerSrc(CollisionBox::Layer::Player);
    this->interactBox->setLayerDst(CollisionBox::Layer::Interact);
    interactBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "Player碰撞了DropItem" << std::endl;
        }
    );
    this->interactBox->setCollidable(true);
    // 受击碰撞箱
    hurtBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->hurtBox->setLayerSrc(CollisionBox::Layer::Player);
    this->hurtBox->setLayerDst(CollisionBox::Layer::Enemy);
    hurtBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "player收到enemy的伤害" << std::endl;
			this->decreaseHP(boxDst->getOwner()->getAD());
        }
    );
    this->hurtBox->setCollidable(true);
    // hit动画callback
    animationHitBox->setCallback(
        [this]() {
            this->hitBox->setCollidable(false);
        }
    );
    animation->setCallback(
        [this]() {
            if (isDead) {
                setBoxY(1000);
                setSpeed(0, 0);
                this->getAnimation()->stop();
            }
        }
    );
}

void Player::update(int delta) {
    if (isExist) {
        Entity::update(delta);
        this->animationHitBox->updateIdxFrame(delta);
        // 碰撞箱更新
        if (isFacingRight) {
            this->hitBox->setBox(
                this->getBoxX(),
                this->getBoxY() + this->getBoxHeight() * 0.2,
                this->getBoxWidth() * 3,
                this->getBoxHeight() / 1.5);
        }
        else {
            this->hitBox->setBox(
                this->getBoxX() - this->getBoxWidth() * 2.0,
                this->getBoxY() + this->getBoxHeight() * 0.2,
                this->getBoxWidth() * 3,
                this->getBoxHeight() / 1.5
            );
        }
        this->interactBox->setBox(
            this->getBoxX(), 
            this->getBoxY(), 
            this->getBoxWidth(), 
            this->getBoxHeight()
        );
        this->hurtBox->setBox(
            this->getBoxX(),
            this->getBoxY(),
            this->getBoxWidth(),
            this->getBoxHeight()
		);
        // 计时器更新
        if (isImproved) {
            this->alcoholTimer->update(delta);
        }
        if (isInvulnerable) {
            this->invulnerableTimer->update(delta);
        }
    }
}

void Player::decreaseHP(int _damage){
    if (!isInvulnerable) {
        HP -= _damage;
        if (HP <= 0 && !isDead) {
            die();
        }
        isInvulnerable = true;
    }
}

void Player::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    // 主角血条
    if (!isImproved) {
        SDL_Rect bgRect = {0, 0, 100, 10 };
        SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)HP / 10)), bgRect.h };
        SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // 红色背景
        SDL_RenderFillRect(SDL_renderer, &bgRect);
        SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // 绿色血条
        SDL_RenderFillRect(SDL_renderer, &hpRect);
    }
    else {
        SDL_Rect bgRect = { 0, 0, 100, 10 };
        SDL_SetRenderDrawColor(SDL_renderer, 255, 255, 0, 255); // 黄色背景
        SDL_RenderFillRect(SDL_renderer, &bgRect);
    }
    // 剑气
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
}