#include "EnemyBase.h"

// EnemyBase 负责把所有敌机共有的血量、尺寸、速度等基础状态先建好。
// 子类只需要继续补充自己的个性化行为。
EnemyBase::EnemyBase(float x, float y, float width, float height, float speed, int hp)
    : Entity(x, y, width, height, speed), hp_(hp)
{
}

// 默认实现为空，表示“这个敌机类型没有开火能力”。
// 这样普通敌机如果不射击，就不必写一份完全空的逻辑。
void EnemyBase::tryFire(std::vector<Bullet>&)
{
}

// scoreValue 在基类里给一个默认值 0，是为了让接口语义完整。
// 真正能出现在战场上的具体敌机类型一般都会重写它。
int EnemyBase::scoreValue() const
{
    return 0;
}

// 普通接触伤害默认是 1，Boss 可以再重写成更高伤害。
int EnemyBase::contactDamage() const
{
    return 1;
}

// 这里默认返回 false，让系统先把大多数敌机都视为普通敌机。
// 只有 BossPlane 才需要显式告诉外部“我是 Boss”。
bool EnemyBase::isBoss() const
{
    return false;
}

// takeHit 统一实现敌机受伤规则：扣血，扣到 0 就失效。
// 这样碰撞系统只需要调用一次 takeHit，不必关心每种敌机的血量字段怎么改。
void EnemyBase::takeHit(int damage)
{
    hp_ -= damage;
    if (hp_ <= 0) {
        active_ = false;
    }
}

// hp getter 主要服务于调试、显示或将来的血条系统。
int EnemyBase::hp() const
{
    return hp_;
}
