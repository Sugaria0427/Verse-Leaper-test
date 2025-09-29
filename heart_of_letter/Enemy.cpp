#include "Enemy.h"

extern Camera* camera;
extern Mix_Chunk* sound_die;
extern Atlas* atlasEnemyDead;

Enemy::Enemy(Animation* _animation,  Box* _EnemyBox, int initHP)
    : GameObject(_animation, _EnemyBox), HP(initHP) {
    // 创建碰撞箱
    collisionBox = CollisionManager::instance()->creatCollisionBox(this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
    this->collisionBox->setLayerSrc(CollisionBox::Layer::Enemy);
    this->collisionBox->setLayerDst(CollisionBox::Layer::Block);
    collisionBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "Enemy 碰撞了Block" << std::endl;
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
    collisionBox->setCollidable(true);
    hurtBox = CollisionManager::instance()->creatCollisionBox(this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
    this->hurtBox->setLayerSrc(CollisionBox::Layer::HurtBox);
    this->hurtBox->setLayerDst(CollisionBox::Layer::HitBox);
    hurtBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "hurtBox 碰撞了剑气" << std::endl;
            this->decreaseHP(5);
        }
    );
    collisionBox->setCollidable(true);
    animation->setCallback(
        [this]() {
            if (isDead) {
                setBoxY(1000);
                setGravity(0, 0);
                setSpeed(0, 0);
                this->getAnimation()->stop();
            }
        }
    );
}

void Enemy::update(int delta) {
    if (isExist) {
        // 下坠
        this->setSpeedY(this->getSpeed().getY() + this->getGravity().getY());  // 累加速度
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
        this->hurtBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
        if (isInvulnerable) {
            Uint32 currentTime = SDL_GetTicks();
            if (currentTime - invulnerableStartTime >= invulnerableDuration) {
                isInvulnerable = false;
            }
        }
    }
}
void Enemy::decreaseHP(int _damage) {
    if (!isInvulnerable) {
        HP -= _damage;
        if (HP <= 0) {
            die();
        }
        isInvulnerable = true;
        invulnerableStartTime = SDL_GetTicks();
    }
}
void Enemy::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    if (HP > 0) {
        const int hpWidth = 100;
        const int hpHeight = 10;
        int hpX = (this->getBoxX() + (this->getBoxWidth() - hpWidth) / 2 - camera->getX()) * camera->getZoom();
        int hpY = (this->getBoxY() - hpHeight - 5 - camera->getY()) * camera->getZoom();
        SDL_Rect bgRect = { hpX, hpY, hpWidth * camera->getZoom(), hpHeight * camera->getZoom() };
        SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)getHP() / 10)), bgRect.h };
        SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(SDL_renderer, &bgRect);
        SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(SDL_renderer, &hpRect);
    }
}

void Enemy::die()
{
    Mix_PlayChannel(-1, sound_die, 0);
    setAnimationAtlas(atlasEnemyDead);
    isDead = true;
}
