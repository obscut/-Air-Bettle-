#pragma once

// Entity 是项目中所有“可出现在战场上的对象”的共同基类。
// 它封装了位置、尺寸、速度、激活状态和矩形碰撞检测，
// 让子类把注意力放在自己的 update / draw 逻辑上。
class Entity
{
protected:
    // x_ / y_ 是左上角坐标，width_ / height_ 是包围盒尺寸，
    // speed_ 是对象的基础移动速度，active_ 表示该对象是否仍然有效。
    float x_;
    float y_;
    float width_;
    float height_;
    float speed_;
    bool active_;

public:
    Entity(float x, float y, float width, float height, float speed);
    virtual ~Entity() = default;

    // update 和 draw 是最核心的多态接口。
    // 不同实体通过重写它们来表现出完全不同的行为和外观。
    virtual void update() = 0;
    virtual void draw() const = 0;

    bool isActive() const;
    void deactivate();

    // 这些几何辅助函数统一提供边界、中心点和尺寸信息，
    // 便于碰撞检测、绘制对齐和道具掉落定位。
    float left() const;
    float top() const;
    float right() const;
    float bottom() const;
    float centerX() const;
    float centerY() const;
    float width() const;
    float height() const;

    // intersects 使用包围盒方式判断两个实体是否相交。
    bool intersects(const Entity& other) const;
};
