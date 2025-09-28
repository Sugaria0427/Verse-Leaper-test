#pragma once
#include "GameObject.h"
class Npc :
    public GameObject
{
public:
    Npc(Animation* _animation, Box* _NpcBox) : GameObject(_animation, _NpcBox) {
        // ´´½¨Åö×²Ïä
        collisionBox = CollisionManager::instance()->creatCollisionBox(this->box->getX(), this->box->getY(), this->box->getWidth(), this->box->getHeight());
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Npc);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Block);
        collisionBox->setOnCollide(
            [this](CollisionBox* boxDst) {
                std::cout << "NpcÅö×²ÁËBlock" << std::endl;
                this->setBoxX(this->getBoxX() + 10);
            }
        );
    }
    ~Npc() {
        CollisionManager::instance()->deleteCollisionBox(collisionBox);
    }
    void update(int delta) override;
private:
    CollisionBox* collisionBox = nullptr;
};