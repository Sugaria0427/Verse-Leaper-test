#pragma once
#include "StateNode.h"

class Enemy01DeadState :
    public StateNode
{
public:
    Enemy01DeadState(GameObject* owner);
    ~Enemy01DeadState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:


};
