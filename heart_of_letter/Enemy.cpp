#include "Enemy.h"

extern Camera* camera;
extern Mix_Chunk* sound_die;
extern Atlas* atlasEnemyDead;
extern Atlas* atlasDropItem01;
extern Atlas* atlasDropItem02;

Enemy::Enemy(GameObject::Tag _tag, Animation* _animation,  Box* _EnemyBox, int initHP, int initAD)
    : Entity(_tag, _animation, _EnemyBox, initHP, initAD){
    invulnerableTimer = new Timer();
    this->invulnerableTimer->setWaitTime(300);
    this->invulnerableTimer->setCallback(
        [this]() {
            isInvulnerable = false;
        }
    );
    hurtBox = CollisionManager::instance()->creatCollisionBox(this, this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
    this->hurtBox->setLayerSrc(CollisionBox::Layer::Enemy);
    this->hurtBox->setLayerDst(CollisionBox::Layer::HitBox);
    hurtBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            std::cout << "hurtBox 碰撞了剑气" << std::endl;            
            this->decreaseHP(boxDst->getOwner()->getAD());
        }
    );
    hurtBox->setCollidable(true);
    animation->setCallback(
        [this]() {
            if (isDead) {
                DropItem* dropItem;
                switch (this->getTag()) {
                case GameObject::Tag::Enemy01:
                    // 产生掉落物
                    dropItem = new DropItem(GameObject::Tag::DropItem01, new Animation(atlasDropItem01, 500), new Box(3600, 1500, 100, 100));
                    break;
                case GameObject::Tag::Enemy02: 
                    // 产生掉落物
                    dropItem = new DropItem(GameObject::Tag::DropItem02, new Animation(atlasDropItem02, 500), new Box(4200, 1500, 100, 100));
                    break;
                default:
                    dropItem = new DropItem(GameObject::Tag::DropItem01, new Animation(atlasDropItem01, 500), new Box(3600, 1500, 100, 100));
                    break;
                }
                dropItem->drop(this->getBoxX(), this->getBoxY());
                GameObjManager::instance()->addGameObj(dropItem);
                // 移出世界外
                setBoxY(1000);
                setGravity(0, 0);
                setSpeed(0, 0);
                // 停止播放动画
                this->getAnimation()->stop();
            }
        }
    );
}

void Enemy::update(int delta) {
    if (isExist) {
        Entity::update(delta);
        this->hurtBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());

        if (isInvulnerable) {
            this->invulnerableTimer->update(delta);
        }
    }
}

void Enemy::decreaseHP(int _damage) {
    if (!isInvulnerable) {
        HP -= _damage;
        if (HP <= 0 && !isDead) {
            die();
        }
        isInvulnerable = true;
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
    // 开始播放死亡动画
    isDead = true;
}
