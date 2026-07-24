#include "PlayerPlane.h"

#include "GameConfig.h"
#include "GraphicsUtil.h"
#include "SpriteManager.h"

#include <algorithm>

// 玩家飞机在构造时直接出生在窗口底部中央附近。
// 这样 reset 时只要重新创建一个 PlayerPlane，就能自然恢复初始状态。
PlayerPlane::PlayerPlane(int worldWidth, int worldHeight)
    : Entity(worldWidth * 0.5f - GameConfig::kPlayerWidth * 0.5f,
             worldHeight - GameConfig::kPlayerHeight - 42.0f,
             static_cast<float>(GameConfig::kPlayerWidth),
             static_cast<float>(GameConfig::kPlayerHeight),
             7.0f),
      hp_(4),
      fireCooldown_(0),
      rapidFireTimer_(0),
      invincibleTimer_(0),
      worldWidth_(worldWidth),
      worldHeight_(worldHeight)
{
}

// 玩家每帧主要更新三类计时器：
// 开火冷却、连发剩余时间、受伤无敌剩余时间。
// 它们都属于“时间驱动状态”，最适合在 update 里统一递减。
void PlayerPlane::update()
{
    if (fireCooldown_ > 0) {
        --fireCooldown_;
    }
    if (rapidFireTimer_ > 0) {
        --rapidFireTimer_;
    }
    if (invincibleTimer_ > 0) {
        --invincibleTimer_;
    }
}

// draw 先画飞机本体，再在无敌期间额外画一个保护圈。
// 这样玩家能明显看出“我虽然被击中了，但短时间内不会再掉血”。
void PlayerPlane::draw() const
{
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_), SpriteManager::instance().player());

    if (invincibleTimer_ > 0) {
        setlinecolor(RGB(120, 220, 255));
        circle(static_cast<int>(centerX()), static_cast<int>(centerY()), static_cast<int>(width_ * 0.58f));
    }
}

// move 根据输入方向移动飞机，然后强制把位置夹在窗口范围内。
// 之所以用 clamp，是因为它写法简洁，而且不容易漏掉边界情况。
void PlayerPlane::move(int dx, int dy)
{
    x_ += dx * speed_;
    y_ += dy * speed_;
    x_ = std::clamp(x_, 0.0f, static_cast<float>(worldWidth_) - width_);
    y_ = std::clamp(y_, 0.0f, static_cast<float>(worldHeight_) - height_);
}

// canFire 把“冷却是否结束”包装成一个明确语义的接口。
// Game 只需要问“能不能开火”，不用知道内部是怎么计时的。
bool PlayerPlane::canFire() const
{
    return fireCooldown_ == 0;
}

// 普通状态和连发状态使用不同的冷却时间，
// 这样同一个玩家对象就能自然表现出“强化后射速更快”的效果。
void PlayerPlane::resetFireCooldown()
{
    fireCooldown_ = rapidFireTimer_ > 0 ? 5 : 11;
}

// createBullets 只负责“如果现在开火，要生成哪些子弹”。
// 它返回的是一个子弹列表，而不是直接塞进战场，目的是让玩家类不依赖 Battlefield。
std::vector<Bullet> PlayerPlane::createBullets() const
{
    std::vector<Bullet> bullets;
    const float mainX = centerX() - GameConfig::kPlayerBulletWidth * 0.5f;
    const float mainY = y_ - GameConfig::kPlayerBulletHeight * 0.55f;
    bullets.emplace_back(mainX, mainY, 0.0f, -10.0f, 1, true);

    // 连发状态额外生成左右两颗副炮子弹，让输出和视觉反馈都更明显。
    if (rapidFireTimer_ > 0) {
        const float sideY = y_ + height_ * 0.15f;
        bullets.emplace_back(x_ + width_ * 0.2f - GameConfig::kPlayerBulletWidth * 0.5f, sideY, -0.5f, -9.2f, 1, true);
        bullets.emplace_back(x_ + width_ * 0.8f - GameConfig::kPlayerBulletWidth * 0.5f, sideY, 0.5f, -9.2f, 1, true);
    }

    return bullets;
}

// takeDamage 先检查无敌状态，再真正扣血。
// 这么做可以防止玩家和一团敌弹重叠时瞬间掉光所有生命值，手感会更公平。
void PlayerPlane::takeDamage(int damage)
{
    if (invincibleTimer_ > 0 || !active_) {
        return;
    }

    hp_ -= damage;
    invincibleTimer_ = 70;
    if (hp_ <= 0) {
        active_ = false;
    }
}

// heal 把血量上限控制在 6，避免无限叠加后破坏平衡。
void PlayerPlane::heal(int amount)
{
    hp_ = (std::min)(hp_ + amount, 6);
}

// 激活连发时使用 max，是为了支持“续杯”逻辑：
// 如果玩家在强化还没结束时又吃到一个连发，就取更长的剩余时间。
void PlayerPlane::activateRapidFire(int frames)
{
    rapidFireTimer_ = (std::max)(rapidFireTimer_, frames);
}

int PlayerPlane::hp() const
{
    return hp_;
}

int PlayerPlane::rapidFireTimer() const
{
    return rapidFireTimer_;
}

bool PlayerPlane::isRapidFireActive() const
{
    return rapidFireTimer_ > 0;
}

bool PlayerPlane::isInvincible() const
{
    return invincibleTimer_ > 0;
}
