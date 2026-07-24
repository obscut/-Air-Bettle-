#include "PowerUp.h"

#include "GraphicsUtil.h"
#include "PlayerPlane.h"
#include "SpriteManager.h"

// 回血道具只需要沿用基类的下落逻辑，所以构造函数本身没有额外工作。
HealPowerUp::HealPowerUp(float x, float y)
    : PowerUpBase(x, y)
{
}

// draw 负责告诉系统“回血道具应该长什么样”。
void HealPowerUp::draw() const
{
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_), SpriteManager::instance().heal());
}

// apply 定义回血道具的核心效果：给玩家恢复 1 点生命值。
void HealPowerUp::apply(PlayerPlane& player)
{
    player.heal(1);
}

// 连发道具同样复用基类的下落逻辑。
RapidFirePowerUp::RapidFirePowerUp(float x, float y)
    : PowerUpBase(x, y)
{
}

// 连发道具使用另一张专属贴图，方便玩家快速识别。
void RapidFirePowerUp::draw() const
{
    drawImageTransparent(static_cast<int>(x_), static_cast<int>(y_), SpriteManager::instance().rapid());
}

// apply 让玩家进入一段时间的强化状态。
// 具体持续多久由这里决定，玩家类只负责接收这个强化请求。
void RapidFirePowerUp::apply(PlayerPlane& player)
{
    player.activateRapidFire(700);
}
