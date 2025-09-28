#pragma once
#include"GameObject.h"
#include"Camera.h"

class Player : public GameObject
{
public:
    // ctor & dtor
    Player(Animation* _animation, Box* _playerBox, int initHP)
        : GameObject(_animation, _playerBox), HP(initHP){
        this->collisionBox->setLayerSrc(CollisionBox::Layer::Player);
        this->collisionBox->setLayerDst(CollisionBox::Layer::Npc);
        collisionBox->setOnCollide(
            []() {
                std::cout << "Player碰撞了Npc" << std::endl;
            }
        );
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
};

