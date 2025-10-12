#include "Player.h"

extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

Player::Player(GameObject::Tag _tag, Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP, int initAD)
    : Entity(_tag, _animation, _playerBox, initHP, initAD), animationHitBox(animationHurtBox){
    invulnerableTimer = new Timer();
    this->invulnerableTimer->setWaitTime(500);
    this->invulnerableTimer->setCallback(
        [this]()
        {
            isInvulnerable = false;
        }
    );
    alcoholCD = new Timer();
    this->alcoholCD->setWaitTime(5000);
    this->alcoholCD->setCallback([this]()
        {
            isAlcoholImproved = false;
            this->setAD(1);
        }
    );
    bowCD = new Timer();
    this->bowCD->setWaitTime(5000);
    this->bowCD->setCallback([this]()
        {
            isBowImproved = false;
            this->setAD(1);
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
    /// Åö×²Ïä
    {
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
        // ÊÜ»÷Åö×²Ïä
        hurtBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->hurtBox->setLayerSrc(CollisionBox::Layer::Player);
        this->hurtBox->setLayerDst(CollisionBox::Layer::Enemy);
        hurtBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "playerÊÕµ½enemyµÄÉËº¦" << std::endl;
                if (!boxDst->getOwner()->getIsDead()) {
                    this->decreaseHP(boxDst->getOwner()->getAD());
                }
            }
        );
        this->hurtBox->setCollidable(true);
    }
    
    
    // hit¶¯»­callback
    animationHitBox->setCallback(
        [this]() {
            this->hitBox->setCollidable(false);
        }
    );
    animation->setCallback(
        [this]() {
            if (isDead) {
                setBoxY(1000);
                HP = 8;
				isDead = false;
            }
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
        this->hurtBox->setBox(
            this->getBoxX(),
            this->getBoxY(),
            this->getBoxWidth(),
            this->getBoxHeight()
		);
        // ¼ÆÊ±Æ÷¸üÐÂ
        if (isAlcoholImproved) {
            this->alcoholCD->update(delta);
        }
        if (isBowImproved) {
            this->bowCD->update(delta);
		}
        if (isInvulnerable) {
            this->invulnerableTimer->update(delta);
        }
        this->attackCD->update(delta);
    }
}

void Player::decreaseHP(int _damage){
    if (!isInvulnerable) {
        HP -= _damage;
        if (HP <= 0 && !isDead) {
			isDead = true;
        }
        isInvulnerable = true;
    }
}

void Player::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    /// Ö÷½ÇÑªÌõ
    {
        // »æÖÆÑªÌõ±³¾°
        SDL_Rect bgRect = { 0, 0, 100, 10 };
        if (!isBowImproved && !isAlcoholImproved) {
            SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255);   // ºìÉ«±³¾°

        }
        else {
            SDL_SetRenderDrawColor(SDL_renderer, 255, 255, 0, 255); // »ÆÉ«±³¾°
        }
        SDL_RenderFillRect(SDL_renderer, &bgRect);
        // »æÖÆÑªÌõ
        SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)HP / 10)), bgRect.h };
        SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // ÂÌÉ«ÑªÌõ
        SDL_RenderFillRect(SDL_renderer, &hpRect);
    }

    // ½£Æø
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
    // »æÖÆ¼¼ÄÜ
    if (Alcohol) {
        alcoholImage = new Image(SDL_renderer, "image\\Alcohol.bmp");
        SDL_Rect rect = { 1230, 670, 50, 50 };
        SDL_RenderCopy(SDL_renderer, this->alcoholImage->getImgTexture(), nullptr, &rect);
    }
    if (Bow) {
        bowImage = new Image(SDL_renderer, "image\\Bow.bmp");
        SDL_Rect rect = { 1180, 670, 50, 50 };
        SDL_RenderCopy(SDL_renderer, this->bowImage->getImgTexture(), nullptr, &rect);
    }
}