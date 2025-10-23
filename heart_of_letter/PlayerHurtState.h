#pragma once
#include "StateNode.h"
#include "Timer.h"
class PlayerHurtState :
    public StateNode
{
public:
    PlayerHurtState(GameObject* owner);
    ~PlayerHurtState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
    Timer* hurtTimer;
};

