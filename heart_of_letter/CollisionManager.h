#pragma once
#include<vector>
#include"CollisionBox.h"
#include"Camera.h"
#include"GameObject.h"

class CollisionManager
{
public:
    // 单例模式获取实例对象
    static CollisionManager* instance();
    // 创建与销毁CollisionBox由collisionManager负责
    CollisionBox* creatCollisionBox(GameObject* owner, int x, int y, int width, int height);
    void deleteCollisionBox(CollisionBox* box) { 
        if (box) {
            delete box;
            box = nullptr;
        }
    }

    void onDebugDraw(SDL_Renderer* SDL_renderer);
    void updateCollision();

    void clear() { boxVec.clear(); }
private:
    CollisionManager() {}
    static CollisionManager* collisionManager;
    std::vector<CollisionBox*> boxVec;
};

