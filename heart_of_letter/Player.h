#pragma once
#include"GameObject.h"
#include"Camera.h"

class Player : public GameObject
{
public:
    // ctor & dtor
    Player(Animation* _animation, Box* _playerBox, int initHP)
        : GameObject(_animation, _playerBox), HP(initHP){
        isExist = true;
        // 创建碰撞箱
        collisionBox = CollisionManager::instance()->creatCollisionBox(box->getX(), box->getY(), box->getWidth(), box->getHeight());
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Player);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Block);
        collisionBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "Player碰撞了Block" << std::endl;
                //this->setBoxY(boxDst->getY() - this->getBoxHeight());
                //this->setSpeedY(0);
                double centerX = this->getBoxX() + this->getBoxWidth() / 2;
                double feetY = this->getBoxY() + this->getBoxHeight();
                double centerDstX = boxDst->getX() + boxDst->getWidth() / 2;
                double headDstY = boxDst->getY();
                if (feetY < headDstY + 30) {
                    this->setBoxY(boxDst->getY() - this->getBoxHeight());
                    this->setSpeedY(0);
                }
                else {
                    if (centerX < centerDstX) {
                        this->setBoxX(boxDst->getX() - this->getBoxWidth());
                    }
                    else {
                        this->setBoxX(boxDst->getX() + boxDst->getWidth());
                    }
                }
                this->setSpeedX(0);
            }
        );
    }
    ~Player() {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
    }
    void update(int delta) override;
    // 获取碰撞箱
    CollisionBox* getCollisionBox() {
        if (collisionBox) {
            return collisionBox;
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
private:
    int HP;
    CollisionBox* collisionBox = nullptr;
};

