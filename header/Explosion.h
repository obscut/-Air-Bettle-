#pragma once

// Explosion 不是可碰撞实体，而是一个纯视觉特效对象。
// 它负责用简单的圆形和椭圆，在若干帧内模拟出“爆炸扩散然后消失”的效果。
class Explosion
{
    // x_ / y_ 是爆炸中心点；
    // frame_ 表示当前播放到第几帧；
    // maxFrames_ 决定动画总时长；
    // large_ 用来区分普通爆炸和 Boss 级大爆炸；
    // active_ 为 false 时说明特效已经播放结束，可以删除。
    float x_;
    float y_;
    int frame_;
    int maxFrames_;
    bool large_;
    bool active_;

public:
    Explosion(float x, float y, bool large);

    // update 推进爆炸动画帧数；
    // draw 负责按当前帧画出扩散中的爆炸；
    // isActive 用来告诉外部这个特效是否还要继续保留。
    void update();
    void draw() const;
    bool isActive() const;
};
