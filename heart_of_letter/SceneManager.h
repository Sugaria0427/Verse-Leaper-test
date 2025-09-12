#pragma once

enum class SceneOption
{
    Menu, Game, Option
};

class SceneManager
{
public:
    SceneManager() {
        option = SceneOption::Menu;
    }
    SceneOption getOption() { return option; }
    SceneOption setOption(SceneOption _option) { option = _option; }
    
private:
    SceneOption option;
};

