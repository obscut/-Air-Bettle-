#include "SpriteManager.h"

#include "GameConfig.h"

#include <cstdlib>
#include <filesystem>
#include <tchar.h>

namespace
{
std::basic_string<TCHAR> toTCharPath(const std::filesystem::path& path)
{
#ifdef UNICODE
    return path.wstring();
#else
    return path.string();
#endif
}
}

// 单例的构造函数保持私有，外部只能通过 instance() 获取唯一资源管理器。
SpriteManager::SpriteManager()
    : initialized_(false)
{
}

// instance 采用函数内静态对象写法。
// 这是现代 C++ 中实现简单单例的一种常见而稳妥的方式。
SpriteManager& SpriteManager::instance()
{
    static SpriteManager manager;
    return manager;
}

// initialize 只允许执行一次，避免重复加载图片、浪费内存和时间。
void SpriteManager::initialize(const std::string& assetRoot)
{
    if (initialized_) {
        return;
    }

    assetRoot_ = assetRoot;
    std::filesystem::create_directories(assetRoot_);

    // 所有正式素材文件名都在这里集中登记，
    // 查看时能一眼知道项目依赖了哪些图片资源。
    resolveSprite(player_, "player.png", GameConfig::kPlayerWidth, GameConfig::kPlayerHeight);
    resolveSprite(enemy_, "enemy.png", GameConfig::kEnemyWidth, GameConfig::kEnemyHeight);
    resolveSprite(bosses_[0], "boss1.png", GameConfig::kBossWidths[0], GameConfig::kBossHeights[0]);
    resolveSprite(bosses_[1], "boss2.png", GameConfig::kBossWidths[1], GameConfig::kBossHeights[1]);
    resolveSprite(bosses_[2], "boss3.png", GameConfig::kBossWidths[2], GameConfig::kBossHeights[2]);
    resolveSprite(bosses_[3], "boss4.png", GameConfig::kBossWidths[3], GameConfig::kBossHeights[3]);
    resolveSprite(heal_, "heal.png", GameConfig::kPowerUpSize, GameConfig::kPowerUpSize);
    resolveSprite(rapid_, "rapid.png", GameConfig::kPowerUpSize, GameConfig::kPowerUpSize);
    resolveSprite(playerBullet_, "player_bullet.png", GameConfig::kPlayerBulletWidth, GameConfig::kPlayerBulletHeight);
    resolveSprite(enemyBullet_, "enemy_bullet.png", GameConfig::kEnemyBulletWidth, GameConfig::kEnemyBulletHeight);
    resolveSprite(backgrounds_[0], "background1.png", GameConfig::kWidth, GameConfig::kHeight);
    resolveSprite(backgrounds_[1], "background2.png", GameConfig::kWidth, GameConfig::kHeight);
    resolveSprite(backgrounds_[2], "background3.png", GameConfig::kWidth, GameConfig::kHeight);
    resolveSprite(backgrounds_[3], "background4.png", GameConfig::kWidth, GameConfig::kHeight);

    initialized_ = true;
}

// 下面这些 getter 的设计目标，是把“资源加载”和“资源使用”彻底分离开。
const IMAGE& SpriteManager::player() const
{
    return player_;
}

const IMAGE& SpriteManager::enemy() const
{
    return enemy_;
}

const IMAGE& SpriteManager::boss(int stageIndex) const
{
    const int safeIndex = stageIndex < 0 ? 0 :
        (stageIndex >= GameConfig::kTotalStages ? GameConfig::kTotalStages - 1 : stageIndex);
    return bosses_[safeIndex];
}

const IMAGE& SpriteManager::heal() const
{
    return heal_;
}

const IMAGE& SpriteManager::rapid() const
{
    return rapid_;
}

const IMAGE& SpriteManager::playerBullet() const
{
    return playerBullet_;
}

const IMAGE& SpriteManager::enemyBullet() const
{
    return enemyBullet_;
}

const IMAGE& SpriteManager::background(int stageIndex) const
{
    const int safeIndex = stageIndex < 0 ? 0 :
        (stageIndex >= GameConfig::kTotalStages ? GameConfig::kTotalStages - 1 : stageIndex);
    return backgrounds_[safeIndex];
}

// resolveSprite 负责把“逻辑名字”映射到“真实文件路径并加载为 IMAGE”。
// 如果关键素材缺失，项目直接报错退出，而不是带着半残资源继续运行。
void SpriteManager::resolveSprite(IMAGE& image, const std::string& fileName, int width, int height) const
{
    const std::filesystem::path path = std::filesystem::path(assetRoot_) / fileName;
    const auto easyXPath = toTCharPath(path);
    if (std::filesystem::exists(path) && loadimage(&image, easyXPath.c_str(), width, height, true) == 0) {
        return;
    }

    reportMissingAsset(fileName);
}

// 缺资源时弹窗报错，比静默失败更适合排查问题。
void SpriteManager::reportMissingAsset(const std::string& fileName) const
{
    std::string message = "Missing required image asset: " + fileName +
        "\nPlease place it in the image folder.";
    MessageBoxA(nullptr, message.c_str(), "Asset Error", MB_OK | MB_ICONERROR);
    std::exit(EXIT_FAILURE);
}
