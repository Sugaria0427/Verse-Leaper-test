#include "Enemy_sub.h"
#include "EnemyDogStates.h"
#include "EnemyEagleStates.h"
#include "EnemyTigerStates.h"
#include "GameObjectManager.h"

class Atlas;
extern Atlas* atlasEnemyTigerBiteBoxRight;
extern Atlas* atlasEnemyTigerBiteBoxLeft;
class Camera;
extern Camera* camera;

EnemyDog::EnemyDog(Tag _tag, Animation* _animation, Box* _EnemyBox) : Enemy(_tag, _animation, _EnemyBox) {
    initDog();
}

EnemyDog::EnemyDog(const EnemyDog& dog) : Enemy(dog), chaseRange(dog.chaseRange) { 
    initDog(); 
}

void EnemyDog::initDog()
{
    // 初始化chaseRange
    this->chaseRange = Box(this->getBoxCenterX() - chaseRange.getWidth() / 2,
        this->getBoxCenterY() - chaseRange.getHeight() / 2,
        1000, 500);
    this->setHP(3);
    this->setAD(1);
    /// 有限状态机
    {
        stateMacine = StateMacine();
        stateMacine.addStateNode("Patrol", new EnemyDogPatrolState(this));
        stateMacine.addStateNode("Chase", new EnemyDogChaseState(this));
        stateMacine.addStateNode("Goback", new EnemyDogGobakState(this));
        stateMacine.addStateNode("Dead", new EnemyDogDeadState(this));
        stateMacine.addStateNode("Hurt", new EnemyDogHurtState(this));
        stateMacine.setInitState("Patrol");
    }
}

void EnemyDog::update(int delta) {
    if (isExist()) {
        Enemy::update(delta);
        // 更新追逐范围
        this->chaseRange.setBoxPosition(
            this->getBoxCenterX() - chaseRange.getWidth() / 2,
            this->getBoxCenterY() - chaseRange.getHeight() / 2
        );
    }
}

EnemyEagle::EnemyEagle(Tag _tag, Animation* _animation, Box* _EnemyBox) : Enemy(_tag, _animation, _EnemyBox) {
    initEagle();
}

EnemyEagle::EnemyEagle(const EnemyEagle& Eagle) : Enemy(Eagle) { 
    initEagle(); 
}

void EnemyEagle::initEagle()
{
    // 初始化patorlRange
    this->patrolRange = Box(this->getBoxCenterX() - patrolRange.getWidth() / 2,
        this->getBoxCenterY() - patrolRange.getHeight() / 2,
        1000, 1000);
    this->setHP(2);
    this->setAD(1);
    this->setGravity(0, 0); // 飞行敌人不受重力影响
    /// 有限状态机
    {
        stateMacine = StateMacine();
        stateMacine.addStateNode("Patrol", new EnemyEaglePatrolState(this));
        stateMacine.addStateNode("Dead", new EnemyEagleDeadState(this));
        stateMacine.addStateNode("Hurt", new EnemyEagleHurtState(this));
        stateMacine.setInitState("Patrol");
    }
}

void EnemyEagle::update(int delta)
{
    if (isExist()) {
        Enemy::update(delta);
        // 更新巡逻范围
        this->patrolRange.setBoxPosition(
            this->getBoxCenterX() - patrolRange.getWidth() / 2,
            this->getBoxCenterY() - patrolRange.getHeight() / 2
        );
	}
}

EnemyTiger::EnemyTiger(Tag _tag, Animation* _animation, Box* _EnemyBox) : Enemy(_tag, _animation, _EnemyBox) {
    initTiger();
}

EnemyTiger::EnemyTiger(const EnemyTiger& tiger)
    : Enemy(tiger), attackRange(tiger.attackRange), jumpRange(tiger.jumpRange) {
    initTiger();
}

void EnemyTiger::initTiger()
{
    // 初始化攻击动画
    this->biteBoxAnimation = Animation(atlasEnemyTigerBiteBoxRight, 300);
    // 设置攻击碰撞箱
    this->biteBox = CollisionManager::instance()->creatCollisionBox(this, 0, 0, 200, 200);
    this->biteBox->setLayerSrc(CollisionBox::Layer::Null);
    this->biteBox->setLayerDst(CollisionBox::Layer::Player);
    this->biteBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            GameObjManager::instance()->getPlayer()->decreaseHP(2);
        }
    );
    this->biteBox->setCollidable(false);
    /// 基础属性
    {
        this->setHP(2);
        this->setAD(1);
        this->attackRange = Box(this->getBoxCenterX() - attackRange.getWidth() / 2,
            this->getBoxCenterY() - attackRange.getHeight() / 2,
            700, 500
        );
        this->jumpRange = Box(this->getBoxCenterX() - jumpRange.getWidth() / 2,
            this->getBoxCenterY() - jumpRange.getHeight() / 2,
            1500, 500
        );
    }
    /// 有限状态机
    {
        stateMacine = StateMacine();
        stateMacine.addStateNode("Idle", new EnemyTigerIdleState(this));
        stateMacine.addStateNode("Attack", new EnemyTigerAttackState(this));
        //stateMacine.addStateNode("Jump", new EnemyTigerJumpState(this));
        //stateMacine.addStateNode("Dead", new EnemyTigerDeadState(this));
        stateMacine.setInitState("Idle");
    }
}

GameObject* EnemyTiger::clone() {
    this->initEntityBox();
    this->initEnemy();
    this->initTiger();
    return this;
}

void EnemyTiger::update(int delta) {
    if (isExist()) {
        Enemy::update(delta);
        // 更新攻击范围和跳跃范围
        this->attackRange.setBoxPosition(
            this->getBoxCenterX() - attackRange.getWidth() / 2,
            this->getBoxCenterY() - attackRange.getHeight() / 2
        );
        this->jumpRange.setBoxPosition(
            this->getBoxCenterX() - jumpRange.getWidth() / 2,
            this->getBoxCenterY() - jumpRange.getHeight() / 2
        );
    }
}

void EnemyTiger::draw(SDL_Renderer* SDL_renderer) {
    Enemy::draw(SDL_renderer);
    // 绘制攻击
    SDL_Texture* swordTex = biteBoxAnimation.getFrameTexture();
    if (biteBox->canCollide()) {
        SDL_Rect* rect = biteBox->getWindowRect(camera);
        SDL_RenderCopyEx(SDL_renderer, swordTex, nullptr, rect, 0, nullptr, biteBoxAnimation.getAtlas()->getFlip());
        delete rect;
    }
}
