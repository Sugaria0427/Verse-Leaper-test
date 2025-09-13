#pragma once

class SceneManager
{
public:
    enum class SceneOption
    {
        Menu, Game, Option
    };
    // ctor & dtor
    SceneManager() : option(SceneOption::Menu) {}
    ~SceneManager() = default;

    SceneOption getOption() { return option; }
    void setOption(SceneOption _option) { option = _option; }
    
private:
    SceneOption option;
};

