#include "Player.h"

extern Camera* camera;

extern class Atlas;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

Player::Player(GameObject::Tag _tag, Animation* _animation, Animation* swordAnimation_, Animation* arrowAnimation_, Box* _playerBox, int initHP, int initAD)
    : Entity(_tag, _animation, _playerBox, initHP, initAD), swordAnimation(swordAnimation_), arrowAnimation(arrowAnimation_) {
    
    /// 持续时间计时器
    {
        // 酒持续时间计时器
        alcoholDur = new Timer();
        this->alcoholDur->setWaitTime(5000);
        this->alcoholDur->setCallback(
            [this]() {
                this->setUsingAlcohol(false);
                this->setAD(1);
            }
        );
        // 弓箭持续时间计时器
        arrowDur = new Timer();
        this->arrowDur->setWaitTime(5000);
        this->arrowDur->setCallback(
            [this]() {
                this->setUsingArrow(false);
                this->setAD(1);
            }
        );
        // 无敌持续时间计时器
        invincibleDur = new Timer();
        this->invincibleDur->setWaitTime(500);
        this->invincibleDur->setCallback(
            [this]()
            {
                isInvincible = false;
            }
        );
    }
    
    /// 冷却
    {
        // 剑冷却
        swordCD = new Timer();
        this->swordCD->setWaitTime(400);   // cd
        this->swordCD->pause();            // 暂停
        this->swordCD->setCallback(
            [this]() {  // 攻击冷却结束
                this->setUsingSword(false); // 设置可攻击
                this->swordCD->pause();     // 暂停冷却计时器
            }
        );
        // 酒冷却
        alcoholCD = new Timer();
        this->alcoholCD->setWaitTime(10000);
        this->alcoholCD->setCallback(
            [this]() {
                isInAlcoholCD = false;
                this->alcoholCD->pause();
            }
        );
        // 弓冷却
        arrowCD = new Timer();
        this->arrowCD->setWaitTime(10000);
        this->arrowCD->setCallback(
            [this]() {
                isInArrowCD = false;
                this->arrowCD->pause();
            }
        );
    }
    
    /// 碰撞箱
    {
        //剑气碰撞箱
        hitBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->hitBox->setLayerSrc(CollisionBox::Layer::HitBox);
        this->hitBox->setLayerDst(CollisionBox::Layer::Enemy);
        hitBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "剑气碰撞了Enemy" << std::endl;
                boxDst->getOwner()->decreaseHP(this->getAD());
            }
        );
        this->hitBox->setCollidable(false);
        //弓箭碰撞箱
        arrowBox_enemy = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY() + 20, 100, 30);
        this->arrowBox_enemy->setLayerSrc(CollisionBox::Layer::Arrow);
        this->arrowBox_enemy->setLayerDst(CollisionBox::Layer::Enemy);
        arrowBox_enemy->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "弓箭碰撞了Enemy" << std::endl;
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
                std::cout << "弓箭碰撞了Block" << std::endl;
                this->arrowBox_enemy->setCollidable(false);
                this->arrowBox_block->setCollidable(false);
            }
        );
        this->arrowBox_block->setCollidable(false);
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
                if (!boxDst->getOwner()->getIsDead()) {
                    this->decreaseHP(boxDst->getOwner()->getAD());
                }
            }
        );
        this->hurtBox->setCollidable(true);
    }
    
    
    // 设置动画callback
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
        // 根据不同移动方向切换面朝方向
        if (this->speed.getX() < 0) {
            this->setFacingRight(false);
        }
        else if (this->speed.getX() > 0) {
            this->setFacingRight(true);
        }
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
        // 计时器更新
        if (this->isUsingAlcohol_) this->alcoholDur->update(delta);
        if (this->isUsingArrow_) this->arrowDur->update(delta);
        if (this->isInvincible) this->invincibleDur->update(delta);
        this->arrowCD->update(delta);
        this->swordCD->update(delta);
        this->alcoholCD->update(delta);
    }
}

void Player::decreaseHP(int _damage){
    if (!isInvincible) {
        HP -= _damage;
        if (HP <= 0 && !isDead_) {
			isDead_ = true;
        }
        isInvincible = true;
    }
}

void Player::useAlcohol() {
    if (!isInAlcoholCD) {
        this->setUsingAlcohol(true);
        this->setAD(5);
        isInAlcoholCD = true;
        alcoholCD->restart();
        alcoholCD->resume();
    }
}

void Player::useArrow() {
    if (!isInArrowCD) {
        this->setUsingArrow(true);
        this->setAD(10);
        isInArrowCD = true;
        arrowCD->restart();
        arrowCD->resume();
    }
}

void Player::drawSkillcd(int x, int y, int width, int height, Timer* timer, SDL_Renderer* renderer)
{
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    float ratio = static_cast<float>(timer->getPassTime()) / timer->getWaitTime();
    int cdWidth = (int)(width * (1.0f - ratio));
    SDL_Rect cdRect = { x, y, cdWidth, height };
    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 128);
    SDL_RenderFillRect(renderer, &cdRect);
}

void Player::drawSkill(int x, int y, int width, int height, SDL_Renderer* renderer, Image* image, const char* path)
{
    image = new Image(renderer, path);
    SDL_Rect rect = { x, y, width, height };
    SDL_RenderCopy(renderer, image->getImgTexture(), nullptr, &rect);
}

void Player::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    /// 主角血条
    {
        // 绘制血条背景
        SDL_Rect bgRect = { 0, 0, 100, 10 };
        if (!(isUsingArrow_ || isUsingAlcohol_)) {
            SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255);   // 红色背景
        }
        else {
            SDL_SetRenderDrawColor(SDL_renderer, 255, 255, 0, 255); // 黄色背景
        }
        SDL_RenderFillRect(SDL_renderer, &bgRect);
        // 绘制血条
        SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)HP / 10)), bgRect.h };
        SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // 绿色血条
        SDL_RenderFillRect(SDL_renderer, &hpRect);
    }
    // 剑气
    SDL_Texture* texture = swordAnimation->getFrameTexture();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, swordAnimation->getAtlas()->getFlip());
        delete rect;
    }
    // 绘制技能
    if (hasAlcohol_) drawSkill(1230, 670, 50, 50, SDL_renderer, alcoholImage, "image\\Alcohol.bmp");
    if (hasArrow_) drawSkill(1180, 670, 50, 50, SDL_renderer, bowImage, "image\\bow.bmp");
    // 技能冷却
    if (isInAlcoholCD) drawSkillcd(1230, 670, 50, 50, alcoholCD, SDL_renderer);
    if (isInArrowCD) drawSkillcd(1180, 670, 50, 50, arrowCD, SDL_renderer);
}