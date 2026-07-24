#pragma once

#include "Entity.h"

// Bullet 统一表示玩家子弹和敌方子弹。
// 通过 fromPlayer_ 区分阵营，通过 vx_ / vy_ 支持直线或轻微散射弹道。
class Bullet : public Entity
{
    // vx_ 和 vy_ 是每一帧的位移速度，damage_ 表示命中伤害。
    float vx_;
    float vy_;
    int damage_;
    bool fromPlayer_;

public:
    Bullet(float x, float y, float vx, float vy, int damage, bool fromPlayer);

    void update() override;
    void draw() const override;

    // 下面这些 getter 主要供碰撞系统判断子弹属性时使用。
    int damage() const;
    bool fromPlayer() const;
};
