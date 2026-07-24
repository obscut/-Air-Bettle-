#include "Explosion.h"

#include <graphics.h>

// 构造函数根据 large 参数决定爆炸持续时长。
// 大爆炸播放更久，能让 Boss 被击毁时更有“重量感”。
Explosion::Explosion(float x, float y, bool large)
    : x_(x),
      y_(y),
      frame_(0),
      maxFrames_(large ? 22 : 14),
      large_(large),
      active_(true)
{
}

// 每次 update 只做一件事：推进到下一帧。
// 当帧数超过总帧数时，就把特效标记为失效。
void Explosion::update()
{
    ++frame_;
    if (frame_ >= maxFrames_) {
        active_ = false;
    }
}

// 中间的实心椭圆像火球，外圈的圆像高温冲击波。
// 这样即使没有序列帧素材，也能做出足够清晰的命中特效。
void Explosion::draw() const
{
    const int radius = (large_ ? 18 : 10) + frame_ * (large_ ? 3 : 2);
    const int alphaFade = 255 - frame_ * (large_ ? 10 : 16);
    const int glow = alphaFade > 40 ? alphaFade : 40;

    setlinecolor(RGB(255, 220, 120));
    setfillcolor(RGB(255, 140, 60));
    fillellipse(static_cast<int>(x_ - radius * 0.5f),
                static_cast<int>(y_ - radius * 0.5f),
                static_cast<int>(x_ + radius * 0.5f),
                static_cast<int>(y_ + radius * 0.5f));

    setlinecolor(RGB(255, glow, 80));
    circle(static_cast<int>(x_), static_cast<int>(y_), radius);
}

// isActive 供 Battlefield 清理已经播放完毕的爆炸。
bool Explosion::isActive() const
{
    return active_;
}
