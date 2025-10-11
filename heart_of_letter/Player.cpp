#include "Player.h"

extern Camera* camera;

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