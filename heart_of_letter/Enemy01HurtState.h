#pragma once
#include "StateNode.h"
#include "Timer.h"

class Enemy01HurtState :
    public StateNode
{
public:
    Enemy01HurtState(GameObject* owner);
    ~Enemy01HurtState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
	Timer* hurtTimer;

};

