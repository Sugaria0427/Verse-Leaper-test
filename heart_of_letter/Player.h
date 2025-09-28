#pragma once
#include"GameObject.h"
#include"Camera.h"

class Player : public GameObject
{
public:
    // ctor & dtor
    Player(Animation* _animation, Animation* animationHurtBox, Box* _playerBox, int initHP)
        : GameObject(_animation, _playerBox), HP(initHP), animationHitBox(animationHurtBox) {
        isExist = true;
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
        //剑气碰撞箱
        hitBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->hitBox->setLayerSrc(CollisionBox::Layer::HurtBox);
        this->hitBox->setLayerDst(CollisionBox::Layer::Enemy);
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
    ~Player() {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
        CollisionManager::instance()->deleteCollisionBox(hitBox);
    }
    void update(int delta) override;
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
        }
        return nullptr;
    }
    CollisionBox* getHitBox() {
        if (hitBox) {
            return hitBox;
        }
        return nullptr;
    }
    //获取生命值
    int getHP() const { return HP; }
    // 设置生命值
    void setHP(int _HP) { HP = _HP; }
    //减生命值
    void decreaseHP(int _damage);
    void draw(SDL_Renderer* SDL_renderer) override;
    Animation* getHitBoxAnimation() const {
        return animationHitBox;
    }
private:
    int HP;
    Animation* animationHitBox;
    CollisionBox* collisionBox = nullptr;
    CollisionBox* hitBox = nullptr;
};

