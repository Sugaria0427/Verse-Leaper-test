#include "PlayerRunState.h"
#include "Player.h"

extern Atlas* atlasPlayerRunRight;
extern Atlas* atlasPlayerRunLeft;
extern Mix_Chunk* sound_run;

void PlayerRunState::onEnter() {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if (player->getSpeed().getX() >= 0)
        player->setAnimationAtlas(atlasPlayerRunRight);
    else
        player->setAnimationAtlas(atlasPlayerRunLeft);
    // 播放走路音效
    runSoundChannel = Mix_PlayChannel(-1, sound_run, -1);
}

void PlayerRunState::update(int delta) {
    Player* player = dynamic_cast<Player*>(this->getOwner());
    if (player->getIsInvincible()) {
        player->setState("Hurt");
        return;
    }
    if (player->willJump()) {
        player->setState("Jump");
    }
    else if (player->getSpeed().getX() == 0) {
        player->setState("Idle");
    }
}

void PlayerRunState::onExit() {
    // 停止走路音效
    int num = Mix_HaltChannel(runSoundChannel);
    runSoundChannel = -1;
}
