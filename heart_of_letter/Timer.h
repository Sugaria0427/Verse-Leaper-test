#include <functional>

class Timer
{
public:
    Timer() = default;
    ~Timer() = default;

    void restart()
    {
        passTime = 0;
        shotted = false;
    }

    void set_wait_time(int val)
    {
        waitTime = val;
    }

    void set_one_shot(bool flag)
    {
        oneShot = flag;
    }

    void set_callback(std::function<void()> callback)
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

    void on_update(int delta)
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

