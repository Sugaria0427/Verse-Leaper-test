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
	// 酒精和弓箭持续时间计时器
    alcoholDur = new Timer();
    this->alcoholDur->setWaitTime(5000);
    this->alcoholDur->setCallback(
        [this](){
            isAlcoholImproved = false;
            this->setAD(1);
        }
    );
    bowDur = new Timer();
    this->bowDur->setWaitTime(5000);
    this->bowDur->setCallback(
        [this](){
            isBowImproved = false;
            this->setAD(1);
        }
    );
    // 设置攻击冷却
    attackCD = new Timer();
    this->attackCD->setWaitTime(400);   // cd
    this->attackCD->pause();            // 暂停
    this->attackCD->setCallback(
        [this]() {  // 攻击冷却结束
            this->setAttack(true);      // 设置可攻击
            this->attackCD->pause();    // 暂停冷却计时器
        }
    );
	//酒精和弓箭冷却
	alcoholCD = new Timer();
	this->alcoholCD->setWaitTime(10000);
	this->alcoholCD->setCallback(
		[this]() {
			alcoholCool = false;
			this->alcoholCD->pause();
		}
	);
	bowCD = new Timer();    
	this->bowCD->setWaitTime(10000);
    this->bowCD->setCallback(
        [this]() {
			bowCool = false;
			this->bowCD->pause();
        }
    );

    /// 碰撞箱
    {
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
                if (!boxDst->getOwner()->getIsDead()) {
                    this->decreaseHP(boxDst->getOwner()->getAD());
                }
            }
        );
        this->hurtBox->setCollidable(true);
    }
    
    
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
                HP = 8;
				isDead = false;
            }
        }
    );
}

void Player::update(int delta) {
    if (isExist) {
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
        // 计时器更新
        if (isAlcoholImproved) {
            this->alcoholDur->update(delta);
        }
        if (isBowImproved) {
            this->bowDur->update(delta);

		}
        if (isInvulnerable) {
            this->invulnerableTimer->update(delta);
        }
        this->bowCD->update(delta);
        this->attackCD->update(delta);
        this->alcoholCD->update(delta);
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

void Player::alcoholImprove() {
    if (!alcoholCool) {
        isAlcoholImproved = true;
        this->setAD(5);
        alcoholCool = true;
        alcoholCD->restart();
        alcoholCD->resume();
    }
}

void Player::bowImprove() {
    if (!bowCool) {
        isBowImproved = true;
        this->setAD(10);
        bowCool = true;
        bowCD->restart();
        bowCD->resume();
    }
}

void Player::drawSkillcd(int x, int y, int width, int height, Timer* timer, SDL_Renderer* renderer)
{
    float ratio = static_cast<float>(timer->getPassTime()) / timer->getWaitTime();
    int cdWidth = (int)(width * (1.0f - ratio));
    SDL_Rect cdRect = { x, y, cdWidth, height };
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 128);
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
        if (!isBowImproved && !isAlcoholImproved) {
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
    SDL_Texture* texture = animationHitBox->getFrameTexture();
    if(hitBox->canCollide()){
        SDL_Rect* rect = hitBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, texture, nullptr, rect, 0, nullptr, animationHitBox->getAtlas()->getFlip());
        delete rect;
    }
    // 绘制技能
    if (Alcohol) {
		drawSkill(1230, 670, 50, 50, SDL_renderer, alcoholImage, "image\\Alcohol.bmp");
    }
    if (Bow) {
		drawSkill(1180, 670, 50, 50, SDL_renderer, bowImage, "image\\bow.bmp");
    }
	// 技能冷却
    if(alcoholCool){
		drawSkillcd(1230, 670, 50, 50, alcoholCD, SDL_renderer);
    }
	if (bowCool) {
		drawSkillcd(1180, 670, 50, 50, bowCD, SDL_renderer);
	}
}