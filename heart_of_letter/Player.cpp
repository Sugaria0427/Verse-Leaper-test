#include "Player.h"

extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

Player::Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP, int initAD)
    : Entity(_animation, _playerBox), HP(initHP), AD(initAD), animationHitBox(animationHurtBox){
    alcoholTimer = new Timer();
    this->alcoholTimer->setWaitTime(1000);
    this->alcoholTimer->setOneShot(false);
    this->alcoholTimer->setCallback([this]()
        {
            std::cout << "攻击强化55555555555555555555555555555555结束";
            isImproved = false;
        });
    attackCD = new Timer();
    this->attackCD->setWaitTime(500);
    this->attackCD->setOneShot(false);
    this->attackCD->setCallback([this]()
        {
            canAttack = true;
        });
    //剑气碰撞箱
    hitBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
    this->hitBox->setLayerDst(CollisionBox::Layer::HurtBox);
    hitBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "剑气碰撞了Enemy" << std::endl;
        }
    );
    this->hitBox->setCollidable(false);
    //互动碰撞箱
    interactBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->interactBox->setLayerSrc(CollisionBox::Layer::Player);
    this->interactBox->setLayerDst(CollisionBox::Layer::Interact);
    interactBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "Player碰撞了DropItem" << std::endl;
        }
    );
    this->interactBox->setCollidable(true);
    // hit动画callback
    animationHitBox->setCallback(
        [this]() {
            this->hitBox->setCollidable(false);
        }
    );
}

void Player::update(int delta) {
    if (isExist) {
        Entity::update(delta);
        // 动画图集更新
        if (this->speed.getX() < 0) {
            this->setAnimationAtlas(atlasPlayerRunLeft);
        }
        else if (this->speed.getX() == 0) {
            if (isFacingRight) {
                this->setAnimationAtlas(atlasPlayerIdleRight);
            }
            else {
                this->setAnimationAtlas(atlasPlayerIdleLeft);
            }
        }
        else {
            this->setAnimationAtlas(atlasPlayerRunRight);
        }
        // 碰撞箱更新
        this->animationHitBox->updateIdxFrame(delta);

        this->interactBox->setBox(
            this->getBoxX(), 
            this->getBoxY(), 
            this->getBoxWidth(), 
            this->getBoxHeight()
        );
        // 计时器更新
        this->alcoholTimer->update(delta);
    }
}

void Player::decreaseHP(int _damage){
    HP-= _damage;
    if (HP < 0) {
        HP = 0;
    }
}

void Player::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    // 主角血条
    SDL_Rect bgRect = {0, 0, 100, 10 };
    SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)getHP() / 10)), bgRect.h };
    SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // 红色背景
    SDL_RenderFillRect(SDL_renderer, &bgRect);
    SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // 绿色血条
    SDL_RenderFillRect(SDL_renderer, &hpRect);
    // 剑气
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
}