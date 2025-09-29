#include "Player.h"

extern Camera* camera;

Player::Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP) 
    : GameObject(_animation, _playerBox), HP(initHP), animationHitBox(animationHurtBox) {
    // 创建碰撞箱
    collisionBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->collisionBox->setLayerSrc(CollisionBox::Layer::Player);
    this->collisionBox->setLayerDst(CollisionBox::Layer::Block);
    collisionBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "Player碰撞了Block" << std::endl;
            // 获得两碰撞箱坐标轴投影重叠长度
            int xLength, yLength;
            this->getCollisionBox()->getOverlapLength(xLength, yLength, boxDst);
            // 获得两box的中心点
            int srcCenterX = (this->box->getX() + this->box->getWidth()) / 2;
            int srcCenterY = (this->box->getY() + this->box->getHeight()) / 2;
            int dstCenterX = (boxDst->getX() + boxDst->getWidth()) / 2;
            int dstCenterY = (boxDst->getY() + boxDst->getHeight()) / 2;
            if (yLength < xLength) {
                if (srcCenterY < dstCenterY) {
                    this->setBoxY(boxDst->getY() - this->getBoxHeight());
                }
                else {
                    this->setBoxY(boxDst->getY() + boxDst->getHeight());
                }
                this->setSpeedY(0);
            }
            else {
                if (srcCenterX > dstCenterX) {
                    this->setBoxX(boxDst->getX() + boxDst->getWidth());
                }
                else {
                    this->setBoxX(boxDst->getX() - this->getBoxWidth());
                }
                this->setSpeedX(0);
            }
        }
    );
    this->setIsExist(true);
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
    // hit动画callback
    animationHitBox->setCallback(
        [this]() {
            this->hitBox->setCollidable(false);
        }
    );
}

void Player::update(int delta) {
    if (isExist) {
        // 下坠
        this->setSpeedY(this->getSpeed().getY() + this->getGravity().getY());  // 累加速度
        // 更新位置坐标
        updatePosition();
        // 更新动画图集
        this->animation->updateIdxFrame(delta);
        this->animationHitBox->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
        if (isFacingRight) {
            this->hitBox->setBox(
                this->getBoxX() - this->getBoxWidth() * 0.2, 
                this->getBoxY() + this->getBoxHeight() * 0.2, 
                this->getBoxWidth() * 3, 
                this->getBoxHeight() / 1.5);
        }
        else {
            this->hitBox->setBox(
                this->getBoxX() - this->getBoxWidth() * 2.2, 
                this->getBoxY() + this->getBoxHeight() * 0.2, 
                this->getBoxWidth() * 3, 
                this->getBoxHeight() / 1.5);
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
        SDL_RenderCopyEx(
            SDL_renderer,
            texture,
            nullptr,
            rect,
            0,
            nullptr,
            animationHitBox->getAtlas()->getFlip()
        );
        delete rect;
    }
}