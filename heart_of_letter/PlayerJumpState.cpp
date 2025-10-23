#include "PlayerJumpState.h"
#include "Player.h"

extern Mix_Chunk* sound_jump;
extern Atlas* atlasPlayerIdleRight;
extern Atlas* atlasPlayerIdleLeft;
extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;

void PlayerJumpState::onEnter() {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    player->setWillJump(false);
    player->jump();
    player->setCanDoubleJump(true);
}

void PlayerJumpState::update(int delta) {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if (player->getIsInvincible()) {
        player->setState("Hurt");
        return;
    }
    if (player->willJump()) {
        player->setWillJump(false);
        if (player->canDoubleJump() && player->hasDoubleJumpSkill()) {
            player->jump();
            player->setCanDoubleJump(false);
        }
    }
    else if (player->isRunning()) {
        if(player->isOnFloor())
            player->setState("Run");
        else {
            if (player->getIsFacingRight())
                player->setAnimationAtlas(atlasPlayerRunRight);
            else
                player->setAnimationAtlas(atlasPlayerRunLeft);
        }
    }
    else if(!player->isRunning()) {
        if(player->isOnFloor())
            player->setState("Idle");
        else {
            if (player->getIsFacingRight())
                player->setAnimationAtlas(atlasPlayerIdleRight);
            else
                player->setAnimationAtlas(atlasPlayerIdleLeft);
        }
    }
}

void PlayerJumpState::onExit() {}
