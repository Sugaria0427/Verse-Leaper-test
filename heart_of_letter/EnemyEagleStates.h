#pragma once
#include "StateNode.h"
#include "Timer.h"
class EnemyEaglePatrolState :
    public StateNode
{
public:
    EnemyEaglePatrolState(GameObject* owner);
    ~EnemyEaglePatrolState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
    Timer patrolTimer_;
    bool isMoveRight_ = false;
};

class EnemyEagleHurtState :
    public StateNode
{
public:
    EnemyEagleHurtState(GameObject* owner);
    ~EnemyEagleHurtState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
    Timer* hurtTimer;
};

class EnemyEagleDeadState :
    public StateNode
{
public:
    EnemyEagleDeadState(GameObject* owner);
    ~EnemyEagleDeadState() = default;
    void onEnter() override;
    void update(int delta) override;
    void onExit() override;
private:
};

