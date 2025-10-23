#pragma once
#include"Map.h"

class InitialMap : public Map 
{
public:
    InitialMap() {}
    ~InitialMap() {}
    void onEnter() override;
    void onExit() override;
};