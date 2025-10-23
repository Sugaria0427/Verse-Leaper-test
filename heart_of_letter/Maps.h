#pragma once
#include"Map.h"

class InitialMap : public Map 
{
public:
    InitialMap(int width, int height);
    ~InitialMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class IceMap : public Map 
{
public:
    IceMap(int width, int height);
    ~IceMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class TigerMap : public Map 
{
public:
    TigerMap(int width, int height);
    ~TigerMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};

class BossMap : public Map 
{
public:
    BossMap(int width, int height);
    ~BossMap() {}
    void onEnter() override;
    void onUpdate(int delta) override;
    void onExit() override;
};