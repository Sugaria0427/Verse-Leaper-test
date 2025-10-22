#pragma once
#include "StateNode.h"
class Enemy01GobakState :
    public StateNode
{
public:
    Enemy01GobakState(GameObject* owner) : StateNode(owner) {}
    ~Enemy01GobakState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
};

