#pragma once
#include "StateNode.h"
#include "Timer.h"

class Enemy01PatrolState :
    public StateNode
{
public:
    Enemy01PatrolState(GameObject* owner);
    ~Enemy01PatrolState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
    Timer patroTimer;
    bool isMoveRight = false;
};

