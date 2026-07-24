#include "Bullet.h"

#include "GameConfig.h"
#include "GraphicsUtil.h"
#include "SpriteManager.h"

// 子弹构造时就根据阵营确定尺寸。
// 这样玩家和敌人的子弹虽然共用一个类，但外观大小仍然可以不同。
Bullet::Bullet(float x, float y, float vx, float vy, int damage, bool fromPlayer)
    : Entity(x, y,
             static_cast<float>(fromPlayer ? GameConfig::kPlayerBulletWidth : GameConfig::kEnemyBulletWidth),
             static_cast<float>(fromPlayer ? GameConfig::kPlayerBulletHeight : GameConfig::kEnemyBulletHeight),
             0.0f),
      vx_(vx),
      vy_(vy),
      damage_(damage),
      fromPlayer_(fromPlayer)
{
}

// update 的工作就是沿着既定速度推进子弹。
// 子弹逻辑保持简单，移动轨迹由 vx_ / vy_ 直接决定，便于复用到直线弹和散射弹。
void Bullet::update()
{
    x_ += vx_;
    y_ += vy_;

    // 飞出屏幕后立刻失效，避免容器里长期堆积看不见的子弹对象。
    if (right() < -20 || left() > GameConfig::kWidth + 40 ||
        bottom() < -30 || top() > GameConfig::kHeight + 40) {
        active_ = false;
    }
}

// draw 不自己管资源路径，只向 SpriteManager 取已经加载好的贴图。
// 这样子弹类只负责“画哪类子弹”，不负责“图片怎么找”。
void Bullet::draw() const
{
    const IMAGE& sprite = fromPlayer_ ? SpriteManager::instance().playerBullet()
                                      : SpriteManager::instance().enemyBullet();
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_), sprite);
}

// damage 和 fromPlayer 是给碰撞系统查询子弹属性用的。
// 把字段保持私有，再通过只读接口暴露，可以减少外部误改状态的风险。
int Bullet::damage() const
{
    return damage_;
}

bool Bullet::fromPlayer() const
{
    return fromPlayer_;
}
