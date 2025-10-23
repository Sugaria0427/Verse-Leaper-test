#include "PlayerIdleState.h"
#include "Player.h"

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;

void PlayerIdleState::onEnter() {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if(player->getIsFacingRight()) 
        player->setAnimationAtlas(atlasPlayerIdleRight);
    else
        player->setAnimationAtlas(atlasPlayerIdleLeft);
}

void PlayerIdleState::update(int delta) {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if (player->getIsInvincible()) {
        player->setState("Hurt");
        return;
    }
    if (player->willJump())
        player->setState("Jump");
    else if (player->getSpeed().getX() != 0)
        player->setState("Run");
}
