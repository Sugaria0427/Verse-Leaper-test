#include "PlayerIdleState.h"
#include "Player.h"

extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;

void PlayerIdleState::onEnter() {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if(player->getIsFacingRight()) 
        player->setAtlas(atlasPlayerIdleRight);
    else
        player->setAtlas(atlasPlayerIdleLeft);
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
