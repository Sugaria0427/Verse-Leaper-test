#include "Player.h"

extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

Player::Player(GameObject::Tag _tag, Animation* _animation, Animation* swordAnimation_, Animation * arrowAnimation_, Box* _playerBox, int initHP, int initAD)
    : Entity(_tag, _animation, _playerBox, initHP, initAD), swordAnimation(swordAnimation_), arrowAnimation(arrowAnimation_) {
    /// ÀäÈ´Ê±¼äÉèÖÃ
    {
        // ÎÞµÐÊ±¼ä
        invulnerableTimer = new Timer();
        this->invulnerableTimer->setWaitTime(500);
        this->invulnerableTimer->setCallback(
            [this]()
            {
                isInvulnerable = false;
            }
        );
        // ¹¥»÷ÀäÈ´
        attackCD = new Timer();
        this->attackCD->setWaitTime(400);   // cd
        this->attackCD->pause();            // ÔÝÍ£
        this->attackCD->setCallback(
            [this]() {  // ¹¥»÷ÀäÈ´½áÊø
                this->setUsingSword(true);      // ÉèÖÃ¿É¹¥»÷
                this->attackCD->pause();    // ÔÝÍ£ÀäÈ´¼ÆÊ±Æ÷
            }
        );
        // ¾ÆÀäÈ´
        alcoholCD = new Timer();
        this->alcoholCD->setWaitTime(5000);
        this->alcoholCD->setCallback([this]()
            {
                isUsingAlcohol_ = false;
                this->setAD(1);
            }
        );
        // ¹­ÀäÈ´
        bowCD = new Timer();
        this->bowCD->setWaitTime(5000);
        this->bowCD->setCallback([this]()
            {
                isUsingArrow_ = false;
                this->setAD(1);
            }
        );
    }
    /// Åö×²Ïä
    {
        //½£ÆøÅö×²Ïä
        hitBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
        this->hitBox->setLayerDst(CollisionBox::Layer::Enemy);
        hitBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "½£ÆøÅö×²ÁËEnemy" << std::endl;
                boxDst->getOwner()->decreaseHP(this->getAD());
            }
        );
        this->hitBox->setCollidable(false);
        //¹­¼ýÅö×²Ïä
        arrowBox_enemy = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY() + 20, 100, 30);
        this->arrowBox_enemy->setLayerSrc(CollisionBox::Layer::Arrow);
        this->arrowBox_enemy->setLayerDst(CollisionBox::Layer::Enemy);
        arrowBox_enemy->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "¹­¼ýÅö×²ÁËEnemy" << std::endl;
                boxDst->getOwner()->decreaseHP(this->getAD() * 2);
                this->arrowBox_enemy->setCollidable(false);
                this->arrowBox_block->setCollidable(false);
            }
        );
        this->arrowBox_enemy->setCollidable(false);
        arrowBox_block = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY() + 20, 100, 30);
        this->arrowBox_block->setLayerSrc(CollisionBox::Layer::Arrow);
        this->arrowBox_block->setLayerDst(CollisionBox::Layer::Block);
        arrowBox_block->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "¹­¼ýÅö×²ÁËBlock" << std::endl;
                this->arrowBox_enemy->setCollidable(false);
                this->arrowBox_block->setCollidable(false);
            }
        );
        this->arrowBox_block->setCollidable(false);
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
    swordAnimation->setCallback(
        [this]() {
            this->hitBox->setCollidable(false);
        }
    );
    animation->setCallback(
        [this]() {
            if (isDead_) {
                setBoxY(1000);
                HP = 8;
				isDead_ = false;
            }
        }
    );
}

void Player::update(int delta) {
    if (isExist_) {
        Entity::update(delta);
        // ¸ù¾Ý²»Í¬ÒÆ¶¯·½ÏòÇÐ»»Ãæ³¯·½Ïò
        if (this->speed.getX() < 0) {
            this->setFacingRight(false);
        }
        else if (this->speed.getX() > 0) {
            this->setFacingRight(true);
        }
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
        if (hitBox->canCollide()) 
            this->swordAnimation->updateIdxFrame(delta);
        if (arrowBox_enemy->canCollide()) {
            this->arrowAnimation->updateIdxFrame(delta);
            this->arrowBox_enemy->setBox(
                arrowBox_enemy->getX() + arrowBox_enemy->speed.getX() * delta,
                arrowBox_enemy->getY() + arrowBox_enemy->speed.getY() * delta,
                arrowBox_enemy->getWidth(),
                arrowBox_enemy->getHeight()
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
        // ¼ÆÊ±Æ÷¸üÐÂ
        if (isUsingAlcohol) {
            this->alcoholCD->update(delta);
        }
        if (isUsingArrow_) {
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
        if (HP <= 0 && !isDead_) {
			isDead_ = true;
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
        if (!isUsingArrow_ && !isUsingAlcohol) {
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
    SDL_Texture* texture = swordAnimation->getFrameTexture();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, swordAnimation->getAtlas()->getFlip());
        delete rect;
    }
    // »æÖÆ¼¼ÄÜ
    if (hasAlcohol_) {
        alcoholImage = new Image(SDL_renderer, "image\\Alcohol.bmp");
        SDL_Rect rect = { 1230, 670, 50, 50 };
        SDL_RenderCopy(SDL_renderer, this->alcoholImage->getImgTexture(), nullptr, &rect);
    }
    if (hasArrow_) {
        bowImage = new Image(SDL_renderer, "image\\Bow.bmp");
        SDL_Rect rect = { 1180, 670, 50, 50 };
        SDL_RenderCopy(SDL_renderer, this->bowImage->getImgTexture(), nullptr, &rect);
    }
}