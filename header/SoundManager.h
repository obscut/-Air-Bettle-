#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

// SoundManager 统一管理项目中的 WAV 音效。
// 通过这个类，Game 和 BossPlane 只需要调用“播放某种声音”，
// 不需要关心具体文件路径和播放参数。
class SoundManager
{
public:
    static SoundManager& instance();

    // initialize 会扫描音频目录，建立“音效用途 -> 实际文件路径”的映射。
    // 这样后续播放时只说“播放开火声”，不用再关心文件名到底是 wav 还是 mp3。
    void initialize(const std::string& assetRoot);

    void playShoot() const;
    void playEnemyShoot() const;
    void playHit() const;
    void playExplosionSmall() const;
    void playExplosionBoss() const;
    void playPowerUp() const;
    void playBossWarning() const;
    void playGameOver() const;

private:
    // soundRoot_ 是音频资源根目录；
    // soundFiles_ 缓存已经找到的音效文件，避免重复查磁盘；
    // initialized_ 保证初始化只执行一次。
    std::filesystem::path soundRoot_;
    std::unordered_map<std::string, std::filesystem::path> soundFiles_;
    bool initialized_;

    SoundManager();

    std::filesystem::path resolveFile(const std::initializer_list<std::string>& candidates) const;
    void cacheFile(const std::string& key, const std::initializer_list<std::string>& candidates);
    void playEffect(const std::string& key) const;
    void playFile(const std::wstring& alias, const std::filesystem::path& filePath, bool loop) const;
};
