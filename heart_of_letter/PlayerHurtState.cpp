#include "PlayerHurtState.h"
#include "GameObjFactory.h"

PlayerHurtState::PlayerHurtState(GameObject* owner) : StateNode(owner) {
    this->hurtTimer = new Timer();
    this->hurtTimer->setWaitTime(1000);
    this->hurtTimer->setCallback(
        [this]() {
            Player* player = dynamic_cast<Player*>(this->getOwner());
            player->setState("Idle");
        });
}
void PlayerHurtState::onEnter() {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    //if(player->getIsFacingRight())
    //    player->setAnimationAtlas(atlasHurtRight);
	//else
	//    player->setAnimationAtlas(atlasHurtLeft);
}
void PlayerHurtState::update(int delta) {
    this->hurtTimer->update(delta);
    //Player* player = dynamic_cast<Player*>(this->getOwner());
    //if (this->getOwner()->getIsDead()) {
    //    player->setState("Dead");
    //    return;
    //}
}
void PlayerHurtState::onExit() {}