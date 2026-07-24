#pragma once

#include "Bullet.h"

#include <vector>

// EnemyBase 是所有敌机类型的抽象基类。
// 普通敌机和 Boss 都继承自它，从而共享血量、受击和碰撞相关行为。
class EnemyBase : public Entity
{
protected:
    // hp_ 统一管理敌机生命值，不同子类通过构造函数给出不同初值。
    int hp_;

public:
    EnemyBase(float x, float y, float width, float height, float speed, int hp);

    // tryFire 默认为空实现，表示“普通敌机不一定会开火”。
    // Boss 或特殊敌机可以重写它来实现自己的弹幕逻辑。
    virtual void tryFire(std::vector<Bullet>& bullets);
    // 不同敌机的分值、接触伤害和 Boss 身份都通过虚函数体现多态差异。
    virtual int scoreValue() const = 0;
    virtual int contactDamage() const;
    virtual bool isBoss() const;

    // takeHit 封装统一的扣血逻辑，子类无需重复实现。
    void takeHit(int damage);
    int hp() const;
};
