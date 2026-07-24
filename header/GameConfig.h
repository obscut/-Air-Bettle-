#pragma once

// 统一收拢项目中的基础常量，避免“魔法数字”分散在多个类里。
// 后续如果要改窗口尺寸、Boss 节奏或帧率，只需要改这里。
struct GameConfig
{
    static constexpr int kTotalStages = 4;
    static constexpr int kWidth = 1280;
    static constexpr int kHeight = 720;
    static constexpr int kPlayerWidth = 128;
    static constexpr int kPlayerHeight = 128;
    static constexpr int kEnemyWidth = 112;
    static constexpr int kEnemyHeight = 112;
    static constexpr int kBossWidths[kTotalStages] = { 320, 320, 320, 320 };
    static constexpr int kBossHeights[kTotalStages] = { 240, 240, 240, 240 };
    static constexpr int kPowerUpSize = 68;
    static constexpr int kPlayerBulletWidth = 24;
    static constexpr int kPlayerBulletHeight = 60;
    static constexpr int kEnemyBulletWidth = 28;
    static constexpr int kEnemyBulletHeight = 54;
    static constexpr int kFrameDelayMs = 16;
    static constexpr int kInitialEnemySpawnInterval = 30;
    static constexpr int kMinimumEnemySpawnInterval = 15;
    static constexpr int kBossScoreStep = 320;
    static constexpr int kInitialBossScore = 180;
    static constexpr int kDifficultyRampFrames = 700;
};
