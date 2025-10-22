#include "Enemy01HurtState.h"
#include "Enemy.h"

Enemy01HurtState::Enemy01HurtState(GameObject* owner) : StateNode(owner) {
	this->hurtTimer = new Timer();
	this->hurtTimer->setWaitTime(500);
	this->hurtTimer->setCallback(
		[this]() {
			Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
			enemy->setState("Patrol");
		});
}

void Enemy01HurtState::onEnter(){
	Enemy* enemy = dynamic_cast<Enemy*>(this->getOwner());
	if (this->getOwner()->getIsDead()) {
		enemy->setState("Dead");
	}
	if(GameObjManager::instance()->getPlayer()->getBoxCenterX() < this->getOwner()->getBoxCenterX()) {
		this->getOwner()->setSpeedX(1);
	}
	else{
		this->getOwner()->setSpeedX(-1);
	}
	if (this->getOwner()->getIsDead()) {
		enemy->setState("Dead");
	}
}

void Enemy01HurtState::update(int delta){
	this->hurtTimer->update(delta);
}

void Enemy01HurtState::onExit(){
}
