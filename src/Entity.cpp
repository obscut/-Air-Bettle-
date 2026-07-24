#include "Entity.h"

// 构造函数负责给所有实体写入最基础的“出生信息”。
// 把这些公共字段统一放在基类中，子类就不需要反复声明和初始化同样的数据。
Entity::Entity(float x, float y, float width, float height, float speed)
    : x_(x), y_(y), width_(width), height_(height), speed_(speed), active_(true)
{
}

// isActive 用来判断对象是否还应该继续参与游戏逻辑。
// 例如被击毁的敌机、飞出屏幕的子弹，都会把 active_ 设为 false。
bool Entity::isActive() const
{
    return active_;
}

// deactivate 的设计目的，是让对象自己或外部系统都能用同一套方式把它标记为失效。
// 这里不直接删除对象，是因为主循环还可能正在遍历容器，统一延后清理更安全。
void Entity::deactivate()
{
    active_ = false;
}

// left / top / right / bottom 这组函数把矩形边界的计算集中封装起来。
// 这样碰撞系统不用知道成员变量的细节，也能稳定拿到边界信息。
float Entity::left() const
{
    return x_;
}

float Entity::top() const
{
    return y_;
}

float Entity::right() const
{
    return x_ + width_;
}

float Entity::bottom() const
{
    return y_ + height_;
}

float Entity::centerX() const
{
    return x_ + width_ * 0.5f;
}

// centerX / centerY 常用于子弹发射点、爆炸中心点、道具掉落点。
// 单独提供函数，比在外面每次手写“x + width / 2”更直观也更不容易出错。
float Entity::centerY() const
{
    return y_ + height_ * 0.5f;
}

float Entity::width() const
{
    return width_;
}

float Entity::height() const
{
    return height_;
}

// intersects 使用最常见的 AABB（轴对齐包围盒）碰撞判断。
// 这种方法足够快，也足够适合当前这种 2D 飞机大战里的矩形判定需求。
bool Entity::intersects(const Entity& other) const
{
    return !(right() < other.left() || left() > other.right() ||
             bottom() < other.top() || top() > other.bottom());
}
