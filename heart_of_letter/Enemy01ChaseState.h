#pragma once
#include "StateNode.h"
#include "Box.h"
class Enemy01ChaseState :
    public StateNode
{
public:
    Enemy01ChaseState(GameObject* owner) : StateNode(owner) {}
    ~Enemy01ChaseState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
    
};