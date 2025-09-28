#pragma once
#include "GameObject.h"
class Npc :
    public GameObject
{
public:
    Npc(Animation* _animation, Box* _NpcBox) : GameObject(_animation, _NpcBox) {
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Npc);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Player);
        collisionBox->setOnCollide(
            [this]() {
                std::cout << "NpcÅö×²ÁËPlayer" << std::endl;
                this->setBoxX(this->getBoxX() + 10);
            }
        );
    }
};