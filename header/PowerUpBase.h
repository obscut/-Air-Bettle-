#pragma once

#include "Entity.h"

class PlayerPlane;

// PowerUpBase 是所有道具的抽象基类。
// 它继承了 Entity 的位置与碰撞能力，并要求子类实现 apply。
class PowerUpBase : public Entity
{
public:
    PowerUpBase(float x, float y);

    void update() override;
    // apply 表示“玩家拾取道具后会发生什么”，
    // 具体效果由不同道具子类通过多态方式实现。
    virtual void apply(PlayerPlane& player) = 0;
};
