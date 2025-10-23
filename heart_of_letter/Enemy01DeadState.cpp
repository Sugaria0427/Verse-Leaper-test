#include "Enemy01DeadState.h"
#include "GameObjFactory.h"
#include "Enemy.h"

class Atlas;

extern Atlas* atlasEnemyDead;
extern Mix_Chunk* sound_die;

Enemy01DeadState::Enemy01DeadState(GameObject* owner) : StateNode(owner){}

void Enemy01DeadState::onEnter() {
	Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
	Mix_PlayChannel(-1, sound_die, 0);
	enemy->setSpeed(0, 0);
	enemy->setAnimationAtlas(atlasEnemyDead);
}

void Enemy01DeadState::update(int delta) {
    Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
    DropItem* dropItem = nullptr;
    if (enemy->willDrop()) {
        switch (enemy->getTag()) {
        case GameObject::Tag::Enemy01:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        case GameObject::Tag::Enemy02:
            // 产生掉落物
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_DoubleJump, enemy->getBoxX(), enemy->getBoxY());
            break;
        default:
            dropItem = GameObjFactory::instance()->createDropItem(GameObject::Tag::DropItem_Alcohol, enemy->getBoxX(), enemy->getBoxY());
            break;
        }
        dropItem->drop(enemy->getBoxX(), enemy->getBoxY());
        GameObjManager::instance()->addGameObj(dropItem);
		enemy->setWillDrop(false);
        enemy->setExist(false);
    }
}

void Enemy01DeadState::onExit() {}