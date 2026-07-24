#include "PowerUpBase.h"

#include "GameConfig.h"

// 所有道具都共用同一套尺寸和下落速度，所以这些公共参数放在基类里初始化。
PowerUpBase::PowerUpBase(float x, float y)
    : Entity(x, y,
             static_cast<float>(GameConfig::kPowerUpSize),
             static_cast<float>(GameConfig::kPowerUpSize),
             2.2f)
{
}

// 默认道具行为是竖直向下飘落。
// 这样具体道具子类只需要关心拾取后效果和外观，不用重复写移动逻辑。
void PowerUpBase::update()
{
    y_ += speed_;
    // 飘出屏幕后失效，等待统一清理。
    if (top() > GameConfig::kHeight + 40) {
        active_ = false;
    }
}
