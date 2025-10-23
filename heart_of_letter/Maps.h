#pragma once
#include"Map.h"

class InitialMap : public Map 
{
public:
    InitialMap();
    ~InitialMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class IceMap : public Map 
{
public:
    IceMap();
    ~IceMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class TigerMap : public Map 
{
public:
    TigerMap();
    ~TigerMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class BossMap : public Map 
{
public:
    BossMap();
    ~BossMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};