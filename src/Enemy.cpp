#include "Enemy.h"

#include "GameConfig.h"
#include "GraphicsUtil.h"
#include "SpriteManager.h"

// 普通敌机生成时会根据初始位置决定向左漂还是向右漂。
// 这么做的目的是让敌机群的轨迹不要完全一致，画面看起来更活。
Enemy::Enemy(float x, float y, float speed)
    : EnemyBase(x, y,
                static_cast<float>(GameConfig::kEnemyWidth),
                static_cast<float>(GameConfig::kEnemyHeight),
                speed, 1),
      drift_(x < GameConfig::kWidth * 0.5f ? 0.35f : -0.35f)
{
}

// 普通敌机的行为很直接：向下飞，同时缓慢左右漂移。
// 撞到左右边界时反向，可以制造“蛇形”一点的飞行感觉。
void Enemy::update()
{
    y_ += speed_;
    x_ += drift_;
    if (left() < 0 || right() > GameConfig::kWidth) {
        drift_ = -drift_;
    }
    // 离开屏幕后失效，等待 Battlefield 统一清理。
    if (top() > GameConfig::kHeight + 40) {
        active_ = false;
    }
}

// 普通敌机使用统一敌机贴图绘制。
void Enemy::draw() const
{
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_), SpriteManager::instance().enemy());
}

// 击毁普通敌机给一个基础分值。
// 额外连击奖励不在这里算，而是交给 GameSession 统一处理。
int Enemy::scoreValue() const
{
    return 15;
}
