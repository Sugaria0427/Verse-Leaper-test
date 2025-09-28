#include "Player.h"

extern Camera* camera;

void Player::update(int delta) {
    if (isExist) {
        // 下坠
        if ((this->getBoxY() >= 720 - 230) && (this->getSpeed().getY() >= 0)) {
            this->setSpeedY(0);
            this->setBoxY(720 - 230);
        }
        else {
            this->setSpeedY(this->getSpeed().getY() + this->getGravity().getY());  // 累加速度
        }
        updatePosition();
        this->animation->updateIdxFrame(delta);
        this->animationHitBox->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setCollidable(true);
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
        this->hitBox->setBox(this->getBoxX() + 200, this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
        this->collisionBox->setCollidable(false);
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
    SDL_Rect bgRect = {0, 0, 100, 10 };
    SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)getHP() / 10)), bgRect.h };
    SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // 红色背景
    SDL_RenderFillRect(SDL_renderer, &bgRect);
    SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // 绿色血条
    SDL_RenderFillRect(SDL_renderer, &hpRect);
    SDL_Texture* texture = animationHitBox->getFrameTex();
    if(hitBox->canCollide()){
        SDL_Rect rect = {
            (int)(hitBox->getX() - camera->getX()),
            (int)(hitBox->getY() - camera->getY()),
            hitBox->getWidth(),
            hitBox->getHeight()
        };
        SDL_RenderCopy(SDL_renderer, texture, nullptr, &rect);
    }
}