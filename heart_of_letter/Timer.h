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
        shotted = false;
    }

    void setWaitTime(int val)
    {
        waitTime = val;
    }

    void setOneShot(bool flag)
    {
        oneShot = flag;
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
            if ((!oneShot || (oneShot && !shotted)) && callback)
                callback();
            shotted = true;
            passTime = 0;
        }
    }

private:
    int passTime = 0;         // 已过时间
    int waitTime = 0;         // 等待时间
    bool paused = false;       // 是否暂停
    bool shotted = false;      // 是否触发
    bool oneShot = false;     // 单次触发
    std::function<void()> callback; // 触发回调
};

