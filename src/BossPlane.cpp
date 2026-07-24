#include "BossPlane.h"

#include "GameConfig.h"
#include "GraphicsUtil.h"
#include "SoundManager.h"
#include "SpriteManager.h"

namespace
{
int clampStageIndex(int stageIndex)
{
    if (stageIndex < 0) {
        return 0;
    }
    if (stageIndex >= GameConfig::kTotalStages) {
        return GameConfig::kTotalStages - 1;
    }
    return stageIndex;
}
}

// Boss 一出生就拥有更大尺寸、更高血量和独立的开火冷却。
// 当前版本把各轮 Boss 的机制保持得更接近：
// 轮数主要影响贴图和背景，手感尽量维持一致。
BossPlane::BossPlane(float x, float y, int stageIndex)
    : EnemyBase(x, y,
                static_cast<float>(GameConfig::kBossWidths[clampStageIndex(stageIndex)]),
                static_cast<float>(GameConfig::kBossHeights[clampStageIndex(stageIndex)]),
                1.5f,
                80),
      horizontalVelocity_(3.1f),
      fireCooldown_(70),
      stageIndex_(clampStageIndex(stageIndex))
{
}

// Boss 的移动分两个阶段：
// 1. 先从屏幕上方缓慢进入战场；
// 2. 进入后在顶部区域左右巡航，形成持续压迫。
void BossPlane::update()
{
    if (y_ < 40.0f) {
        y_ += speed_;
    } else {
        x_ += horizontalVelocity_;
        if (left() < 10.0f || right() > GameConfig::kWidth - 10.0f) {
            horizontalVelocity_ = -horizontalVelocity_;
        }
    }

    // 冷却每帧递减，到 0 之后 tryFire 才允许真正发射子弹。
    if (fireCooldown_ > 0) {
        --fireCooldown_;
    }
}

// Boss 使用专属贴图绘制，和普通敌机明显区分。
void BossPlane::draw() const
{
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_),
                         SpriteManager::instance().boss(stageIndex_),
                         kChromaKey, 72);
}

// tryFire 负责 Boss 的三连发弹幕。
// 当前版本把 Boss 攻击简化成单发直线子弹，
// 让每一轮都更容易上手。
void BossPlane::tryFire(std::vector<Bullet>& bullets)
{
    if (fireCooldown_ > 0 || !active_) {
        return;
    }

    const float startX = centerX() - 8.0f;
    const float baseY = y_ + height_ - 6.0f;
    bullets.emplace_back(startX, baseY, 0.0f, 6.4f, 1, false);
    fireCooldown_ = 58;
    SoundManager::instance().playEnemyShoot();
}

// Boss 分值高于普通敌机，体现阶段性目标的奖励感。
int BossPlane::scoreValue() const
{
    return 250;
}

// Boss 本体撞到玩家时伤害更高。
int BossPlane::contactDamage() const
{
    return 1;
}

// 显式声明自己是 Boss，供刷怪控制、爆炸表现和掉落规则判断。
bool BossPlane::isBoss() const
{
    return true;
}

int BossPlane::stageIndex() const
{
    return stageIndex_;
}
