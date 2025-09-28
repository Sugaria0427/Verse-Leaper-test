#pragma once
#include "GameObject.h"
class Npc :
    public GameObject
{
public:
    Npc(Animation* _animation, Box* _NpcBox) : GameObject(_animation, _NpcBox) {
        // 创建碰撞箱
        collisionBox = CollisionManager::instance()->creatCollisionBox(this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Npc);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Block);
        collisionBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "Npc碰撞了Block" << std::endl;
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
    }
    ~Npc() {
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
private:
    CollisionBox* collisionBox = nullptr;
};