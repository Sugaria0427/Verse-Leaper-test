#include "Player.h"

extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

Player::Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP, int initAD)
    : Entity(_animation, _playerBox), HP(initHP), AD(initAD), animationHitBox(animationHurtBox){
    alcoholCD = new Timer();
    this->alcoholCD->setWaitTime(1000);
    this->alcoholCD->setCallback(
        [this]() {
            std::cout << "¹¥»÷Ç¿»¯55555555555555555555555555555555½áÊø";
            isImproved = false;
        }
    );
    // ÉèÖÃ¹¥»÷ÀäÈ´
    attackCD = new Timer();
    this->attackCD->setWaitTime(400);   // cd
    this->attackCD->pause();            // ÔÝÍ£
    this->attackCD->setCallback(
        [this]() {  // ¹¥»÷ÀäÈ´½áÊø
            this->setAttack(true);      // ÉèÖÃ¿É¹¥»÷
            this->attackCD->pause();    // ÔÝÍ£ÀäÈ´¼ÆÊ±Æ÷
        }
    );
    //½£ÆøÅö×²Ïä
    hitBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
    this->hitBox->setLayerDst(CollisionBox::Layer::HurtBox);
    hitBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "½£ÆøÅö×²ÁËEnemy" << std::endl;
        }
    );
    this->hitBox->setCollidable(false);
    //»¥¶¯Åö×²Ïä
    interactBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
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
        // ¶¯»­Í¼¼¯¸üÐÂ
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
        // Åö×²Ïä¸üÐÂ
        this->animationHitBox->updateIdxFrame(delta);

        this->interactBox->setBox(
            this->getBoxX(), 
            this->getBoxY(), 
            this->getBoxWidth(), 
            this->getBoxHeight()
        );
        // ¼ÆÊ±Æ÷¸üÐÂ
        this->alcoholCD->update(delta);
        this->attackCD->update(delta);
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
    SDL_Rect bgRect = {0, 0, 100, 10 };
    SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)getHP() / 10)), bgRect.h };
    SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // ºìÉ«±³¾°
    SDL_RenderFillRect(SDL_renderer, &bgRect);
    SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // ÂÌÉ«ÑªÌõ
    SDL_RenderFillRect(SDL_renderer, &hpRect);
    // ½£Æø
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
}