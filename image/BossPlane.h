#pragma once

#include "EnemyBase.h"

// BossPlane 表示关卡中的 Boss 敌机。
// 和普通敌机相比，它拥有更高血量、左右巡航和主动发射弹幕的能力。
class BossPlane : public EnemyBase
{
    // horizontalVelocity_ 记录 Boss 当前水平方向的移动速度，
    // fireCooldown_ 控制下一轮弹幕什么时候可以再次发射。
    float horizontalVelocity_;
    int fireCooldown_;
    int stageIndex_;

public:
    BossPlane(float x, float y, int stageIndex);

    void update() override;
    void draw() const override;
    void tryFire(std::vector<Bullet>& bullets) override;
    int scoreValue() const override;
    int contactDamage() const override;
    bool isBoss() const override;
    int stageIndex() const;
};
