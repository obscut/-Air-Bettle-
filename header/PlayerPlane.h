#pragma once

#include "Bullet.h"
#include "Entity.h"

#include <vector>

// PlayerPlane 表示玩家可操作的飞机对象。
// 它继承自 Entity，复用了基础位置、尺寸和碰撞能力，
// 同时额外封装了血量、射击冷却、无敌帧和连发增益。
class PlayerPlane : public Entity
{
    // hp_ 是生命值；
    // fireCooldown_ 控制发射频率；
    // rapidFireTimer_ 表示连发道具剩余时间；
    // invincibleTimer_ 是受伤后的短暂无敌时间。
    int hp_;
    int fireCooldown_;
    int rapidFireTimer_;
    int invincibleTimer_;
    int worldWidth_;
    int worldHeight_;

public:
    PlayerPlane(int worldWidth, int worldHeight);

    void update() override;
    void draw() const override;
    // move 接收方向输入，并负责把飞机限制在窗口内。
    void move(int dx, int dy);

    bool canFire() const;
    void resetFireCooldown();
    // createBullets 把一次开火需要生成的子弹整体返回，
    // 普通状态和连发状态会生成不同数量的子弹。
    std::vector<Bullet> createBullets() const;
    void takeDamage(int damage);
    void heal(int amount);
    void activateRapidFire(int frames);

    int hp() const;
    int rapidFireTimer() const;
    bool isRapidFireActive() const;
    bool isInvincible() const;
};
