#pragma once

#include "GameConfig.h"

#include <string>

// GameState 只描述“当前处于哪个界面/流程阶段”，
// 具体渲染和逻辑仍由 Game 控制器负责分发。
enum class GameState
{
    Menu,
    Playing,
    GameOver,
    Victory
};

class GameSession
{
    // 这一组字段专门记录“本局数据”和“流程状态”，
    // 不掺杂飞机、子弹之类的战场对象，体现职责分离。
    GameState state_;
    int frameCount_;
    int score_;
    int bestScore_;
    int enemySpawnInterval_;
    int nextBossScore_;
    int comboCount_;
    int comboTimer_;
    int lastKillBonus_;
    int currentStage_;
    bool bossSpawnedForStage_;
    int stageBannerTimer_;
    int stageBannerIndex_;

public:
    GameSession();

    // 开新局时重置对局数据，但保留历史最高分。
    void resetForNewGame();
    // 主循环每走一帧就累加一次，供刷怪、背景和难度系统使用。
    void advanceFrame();
    // 所有得分统一走这里，避免分数修改分散在各个类中。
    void recordScore(int value);
    // 连续击毁敌机会累计连击，形成额外加分与更强的表现反馈。
    void registerKill(int baseScore);
    // 游戏结束时统一结算最高分，并把状态切到 GameOver。
    void markGameOver();
    // 根据帧数逐步提高难度，让普通敌机刷新越来越快。
    void updateDifficulty();
    // 刷出 Boss 后把下一次 Boss 门槛向后推进。
    void advanceBossThreshold();
    // 当前关的 Boss 登场后标记，避免同关重复生成。
    void markBossSpawned();
    // 击败当前关 Boss 后推进关卡；四关全部完成则进入 Victory。
    void completeBossStage();

    GameState state() const;
    void setState(GameState state);
    int frameCount() const;
    int score() const;
    int bestScore() const;
    int enemySpawnInterval() const;
    int nextBossScore() const;
    int comboCount() const;
    int comboTimer() const;
    int lastKillBonus() const;
    int currentStage() const;
    int stageBannerTimer() const;
    int totalStages() const;
    std::string stageBannerText() const;
    bool isComboActive() const;
    bool hasPendingStageBanner() const;
    bool hasMoreStages() const;
    bool bossSpawnedForStage() const;
    bool shouldSpawnEnemy() const;
    bool shouldSpawnBoss() const;
};
