#pragma once
#include <functional>
#include"Updatable.h"

class Timer : public Updatable
{
public:
    Timer() = default;
    ~Timer() = default;

    void restart()
    {
        passTime = 0;
    }

    void setWaitTime(int val)
    {
        waitTime = val;
    }

    void setCallback(std::function<void()> callback)
    {
        this->callback = callback;
    }

    void pause()
    {
        paused = true;
    }

    void resume()
    {
        paused = false;
    }

    void update(int delta) override
    {
        if (paused)
            return;

        passTime += delta;
        if (passTime >= waitTime)
        {
            if (callback)
                callback();
            passTime = 0;
        }
    }

private:
    int passTime = 0;         // 已过时间
    int waitTime = 0;         // 等待时间
    bool paused = false;       // 是否暂停
    std::function<void()> callback; // 触发回调
};

