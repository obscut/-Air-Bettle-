#include "SoundManager.h"

#include <windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <cctype>
#include <filesystem>

#pragma comment(lib, "winmm.lib")

// 和 SpriteManager 一样，SoundManager 也用单例保证全局只有一份音频管理器。
SoundManager::SoundManager()
    : initialized_(false)
{
}

// instance 返回唯一的音效管理器对象。
SoundManager& SoundManager::instance()
{
    static SoundManager manager;
    return manager;
}

// initialize 负责扫描并缓存各类音效文件。
// 它允许同一种逻辑音效对应多个候选文件名，减少素材命名不一致带来的麻烦。
void SoundManager::initialize(const std::string& assetRoot)
{
    if (initialized_) {
        return;
    }

    soundRoot_ = assetRoot;
    std::filesystem::create_directories(soundRoot_);
    cacheFile("shoot", { "shoot" });
    cacheFile("enemy_shoot", { "enemy_shoot" });
    cacheFile("hit", { "hit" });
    cacheFile("explosion_small", { "explosion_small", "explotion_small" });
    cacheFile("explosion_boss", { "explosion_boss", "explotion_boss" });
    cacheFile("powerup", { "powerup" });
    cacheFile("boss_warning", { "boss_warning" });
    cacheFile("game_over", { "game_over" });
    cacheFile("bgm", { "goingon", "bgm", "background" });
    initialized_ = true;

    // 如果找到了背景音乐，就在初始化结束后立刻循环播放。
    const auto it = soundFiles_.find("bgm");
    if (it != soundFiles_.end()) {
        playFile(L"bgm", it->second, true);
    }
}

// resolveFile 会按“候选文件名 + 常见扩展名”的方式尝试查找。
// 如果没找到，再退一步遍历目录按 stem 匹配，兼容大小写差异。
std::filesystem::path SoundManager::resolveFile(const std::initializer_list<std::string>& candidates) const
{
    static const std::initializer_list<std::string> extensions = { ".wav", ".mp3" };

    // 第一轮：最直接的精确路径尝试。
    for (const auto& candidate : candidates) {
        for (const auto& extension : extensions) {
            const auto path = soundRoot_ / (candidate + extension);
            if (std::filesystem::exists(path)) {
                return path;
            }
        }
    }

    // 第二轮：遍历目录，做不区分大小写的文件名匹配，提高容错率。
    for (const auto& entry : std::filesystem::directory_iterator(soundRoot_)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        std::string stem = entry.path().stem().string();
        std::transform(stem.begin(), stem.end(), stem.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });

        for (const auto& candidate : candidates) {
            std::string normalized = candidate;
            std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
            });
            if (stem == normalized) {
                return entry.path();
            }
        }
    }

    return {};
}

// cacheFile 的职责很小：找到就记下来，找不到就先跳过。
// 这样某个音效缺失时不会阻止整个程序启动。
void SoundManager::cacheFile(const std::string& key, const std::initializer_list<std::string>& candidates)
{
    const auto resolved = resolveFile(candidates);
    if (!resolved.empty()) {
        soundFiles_[key] = resolved;
    }
}

// playFile 是底层播放接口。
// 它通过 MCI 命令让 Windows 打开并播放指定音频文件，支持一次性播放和循环播放。
void SoundManager::playFile(const std::wstring& alias, const std::filesystem::path& filePath, bool loop) const
{
    if (filePath.empty()) {
        return;
    }

    const std::wstring type = filePath.extension() == L".mp3" ? L"mpegvideo" : L"waveaudio";
    mciSendStringW((L"close " + alias).c_str(), nullptr, 0, nullptr);
    mciSendStringW((L"open \"" + filePath.wstring() + L"\" type " + type + L" alias " + alias).c_str(), nullptr, 0, nullptr);
    mciSendStringW((L"play " + alias + (loop ? L" repeat" : L" from 0")).c_str(), nullptr, 0, nullptr);
}

// playEffect 是“按逻辑名字播放音效”的统一入口。
// 它会先查缓存，再把请求转给更底层的 playFile。
void SoundManager::playEffect(const std::string& key) const
{
    if (!initialized_) {
        return;
    }

    const auto it = soundFiles_.find(key);
    if (it == soundFiles_.end()) {
        return;
    }

    std::wstring alias = L"sfx_";
    alias.append(key.begin(), key.end());
    playFile(alias, it->second, false);
}

// 下面这些包装函数的意义，是把字符串 key 隐藏起来，
// 让上层代码直接调用语义明确的接口，如 playShoot / playGameOver。
void SoundManager::playShoot() const
{
    playEffect("shoot");
}

void SoundManager::playEnemyShoot() const
{
    playEffect("enemy_shoot");
}

void SoundManager::playHit() const
{
    playEffect("hit");
}

void SoundManager::playExplosionSmall() const
{
    playEffect("explosion_small");
}

void SoundManager::playExplosionBoss() const
{
    playEffect("explosion_boss");
}

void SoundManager::playPowerUp() const
{
    playEffect("powerup");
}

void SoundManager::playBossWarning() const
{
    playEffect("boss_warning");
}

void SoundManager::playGameOver() const
{
    playEffect("game_over");
}
