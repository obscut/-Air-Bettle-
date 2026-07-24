#pragma once

#include "GameConfig.h"

#include <graphics.h>
#include <string>

// SpriteManager 采用单例模式统一管理贴图资源。
// 项目中的飞机、子弹、道具都只从这里取图，避免各个类重复加载资源。
class SpriteManager
{
public:
    static SpriteManager& instance();

    // initialize 会加载 assets/images 中的正式素材，找不到就直接报错。
    void initialize(const std::string& assetRoot);

    // 下面这些接口返回已经准备好的贴图引用，
    // 调用方只关心“拿哪张图”，不用关心图是从哪里加载来的。
    const IMAGE& player() const;
    const IMAGE& enemy() const;
    const IMAGE& boss(int stageIndex) const;
    const IMAGE& heal() const;
    const IMAGE& rapid() const;
    const IMAGE& playerBullet() const;
    const IMAGE& enemyBullet() const;
    const IMAGE& background(int stageIndex) const;

private:
    // initialized_ 保证资源初始化只执行一次。
    bool initialized_;
    IMAGE player_;
    IMAGE enemy_;
    IMAGE bosses_[GameConfig::kTotalStages];
    IMAGE heal_;
    IMAGE rapid_;
    IMAGE playerBullet_;
    IMAGE enemyBullet_;
    IMAGE backgrounds_[GameConfig::kTotalStages];
    std::string assetRoot_;

    SpriteManager();
    // resolveSprite 负责按固定文件名查找正式素材，找不到时直接报错退出。
    void resolveSprite(IMAGE& image, const std::string& fileName, int width, int height) const;
    // reportMissingAsset 会给出明确错误，方便定位缺失的图片文件。
    void reportMissingAsset(const std::string& fileName) const;
};
