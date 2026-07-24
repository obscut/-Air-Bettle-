#pragma once

#include "EnemyBase.h"

// Enemy 是最常见的普通敌机。
// 它的职责很单纯：从屏幕上方向下飞，带一点左右漂移，
// 被玩家击毁后提供基础分数。
class Enemy : public EnemyBase
{
    // drift_ 表示横向漂移速度。
    // 之所以单独保存，而不是每帧临时算，是因为敌机需要在撞到边界后反向飞行。
    float drift_;

public:
    Enemy(float x, float y, float speed);

    void update() override;
    void draw() const override;
    int scoreValue() const override;
};
