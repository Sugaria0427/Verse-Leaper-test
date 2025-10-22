#include "Enemy.h"
#include "GameObjFactory.h"
#include "Enemy01PatrolState.h"
#include "Enemy01ChaseState.h"
#include "Enemy01GobakState.h"

extern Camera* camera;
extern Mix_Chunk* sound_die;
extern Atlas* atlasEnemyDead;
extern Atlas* atlasDropItem_Alcohol;
extern Atlas* atlasDropItem_DoubleJump;

Enemy::Enemy(GameObject::Tag _tag, Animation* _animation,  Box* _EnemyBox)
    : Entity(_tag, _animation, _EnemyBox) {
    initEnemy(_tag);
}

Enemy::Enemy(const Enemy& enemy)
    : isInvincible(enemy.isInvincible),
    Entity(enemy)
{
    initEnemy(enemy.getTag());
}

void Enemy::update(int delta) {
    if (isExist_) {
        Entity::update(delta);
        this->hurtBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
        this->chaseRange.setBoxPosition(this->getBoxCenterX() - chaseRange.getWidth() / 2, 
            this->getBoxCenterY() - chaseRange.getHeight() / 2);
        if (isInvincible) {
            this->invincibleDur->update(delta);
        }
    }
}

void Enemy::decreaseHP(int _damage) {
    if (!isInvincible) {
        HP -= _damage;
        if (HP <= 0 && !isDead_) {
            die();
        }
        isInvincible = true;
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
    isDead_ = true;
}

void Enemy::initEnemy(GameObject::Tag _tag)
{
    switch (_tag) {
    case GameObject::Tag::Enemy01:
        this->setHP(5);
        this->setAD(1);
        /// 有限状态机
        {
            chaseRange.setBox(this->getBoxCenterX() - chaseRange.getWidth() / 2,
                this->getBoxCenterY() - chaseRange.getHeight() / 2, 
                1000,
                500
            );
            stateMacine = StateMacine();
            stateMacine.addStateNode("Patrol", new Enemy01PatrolState(this));
            stateMacine.addStateNode("Chase", new Enemy01ChaseState(this));
            stateMacine.addStateNode("Goback", new Enemy01GobakState(this));
            stateMacine.setInitState("Patrol");
        }
        break;
    case GameObject::Tag::Enemy02:
        this->setHP(10);
        this->setAD(2);
        /// 有限状态机
        {
            stateMacine = StateMacine();
        }
        break;
    }
    invincibleDur = new Timer();
    this->invincibleDur->setWaitTime(300);
    this->invincibleDur->setCallback(
        [this]() {
            isInvincible = false;
        }
    );
    hurtBox = CollisionManager::instance()->creatCollisionBox(this, this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
    this->hurtBox->setLayerSrc(CollisionBox::Layer::Enemy);
    this->hurtBox->setLayerDst(CollisionBox::Layer::Null);
    hurtBox->setCollidable(true);
    animation->setCallback(
        [this]() {
            if (isDead_) {
                DropItem* dropItem = nullptr;
                switch (this->getTag()) {
                case GameObject::Tag::Enemy01:
                    // 产生掉落物
                    dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, this->getBoxX(), this->getBoxY());
                    break;
                case GameObject::Tag::Enemy02:
                    // 产生掉落物
                    dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_DoubleJump, this->getBoxX(), this->getBoxY());
                    break;
                default:
                    dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, this->getBoxX(), this->getBoxY());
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
