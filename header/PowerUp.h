#pragma once

#include "PowerUpBase.h"

// HealPowerUp：恢复玩家生命值。
class HealPowerUp : public PowerUpBase
{
public:
    HealPowerUp(float x, float y);

    void draw() const override;
    void apply(PlayerPlane& player) override;
};

// RapidFirePowerUp：给玩家一段时间的强化连发效果。
class RapidFirePowerUp : public PowerUpBase
{
public:
    RapidFirePowerUp(float x, float y);

    void draw() const override;
    void apply(PlayerPlane& player) override;
};
