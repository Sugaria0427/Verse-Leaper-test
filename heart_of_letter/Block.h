#pragma once
#include "GameObject.h"
#include "Player.h"

extern Mix_Chunk* sound_run;
extern Mix_Chunk* sound_run_grass;
extern Mix_Chunk* sound_run_ice;

class Block :
    public GameObject
{
public:
    // ctor & dtor
    Block(GameObject::Tag _tag, Animation* _animation, Box* _Box);
    Block(const Block& block);
    ~Block() override {}
    GameObject* clone() override { 
        Block* block = new Block(*this);
        if(getTag() == GameObject::Tag::Block_Cloud){
            block->setExist(false);
		}
		return block;
    }
    // getters&setters
    void setExist(bool isExist_) override {
        this->isExist_ = isExist_;
        collisionBox->setCollidable(isExist_);
    }
    CollisionBox* getCollisionBox() { return collisionBox; }
    void update(int delta) override;
    void initCollisionBox();
private:
    CollisionBox* collisionBox = nullptr;
};

