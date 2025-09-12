#pragma once

enum class SceneOption { MenuScene, GameScene };

class Scene
{
public:
    void on_enter();
    void on_quit();
};

