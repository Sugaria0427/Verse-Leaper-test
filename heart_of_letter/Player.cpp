#include "Player.h"

extern Camera* camera;

Player::Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP, int initAD)
    : Entity(_animation, _playerBox, initHP, initAD), animationHitBox(animationHurtBox){
    alcoholTimer = new Timer();
    this->alcoholTimer->setWaitTime(5000);
    this->alcoholTimer->setOneShot(false);
    this->alcoholTimer->setCallback([this]()
        {
            isImproved = false;
            this->setAD(1);
        });
    //½£ÆøÅö×²Ïä
    hitBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
    this->hitBox->setLayerDst(CollisionBox::Layer::HurtBox);
    hitBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "½£ÆøÅö×²ÁËEnemy" << std::endl;
        }
    );
    this->hitBox->setCollidable(false);
    //»¥¶¯Åö×²Ïä
    interactBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->interactBox->setLayerSrc(CollisionBox::Layer::Player);
    this->interactBox->setLayerDst(CollisionBox::Layer::Interact);
    interactBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "PlayerÅö×²ÁËDropItem" << std::endl;
        }
    );
    this->interactBox->setCollidable(true);
    // hit¶¯»­callback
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
        // Åö×²Ïä¸üÐÂ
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
        // ¼ÆÊ±Æ÷¸üÐÂ
        if (isImproved) {
            this->alcoholTimer->update(delta);
        }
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
    // Ö÷½ÇÑªÌõ
    if (!isImproved) {
        SDL_Rect bgRect = {0, 0, 100, 10 };
        SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)HP / 10)), bgRect.h };
        SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // ºìÉ«±³¾°
        SDL_RenderFillRect(SDL_renderer, &bgRect);
        SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // ÂÌÉ«ÑªÌõ
        SDL_RenderFillRect(SDL_renderer, &hpRect);
    }
    else {
        SDL_Rect bgRect = { 0, 0, 100, 10 };
        SDL_SetRenderDrawColor(SDL_renderer, 255, 255, 0, 255); // »ÆÉ«±³¾°
        SDL_RenderFillRect(SDL_renderer, &bgRect);
    }
    // ½£Æø
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
}