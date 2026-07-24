#include "GameSession.h"

#include <algorithm>
#include <array>

namespace
{
constexpr std::array<const char*, GameConfig::kTotalStages> kStageBannerTexts = {
    "ROUND 1 CLEAR",
    "ROUND 2 CLEAR",
    "ROUND 3 CLEAR",
    "ROUND 4 CLEAR"
};
}

// 构造函数给“刚打开程序时的默认状态”设初值：
// 先停留在菜单界面，分数为 0，Boss 门槛和刷新间隔使用初始配置。
GameSession::GameSession()
    : state_(GameState::Menu),
      frameCount_(0),
      score_(0),
      bestScore_(0),
      enemySpawnInterval_(GameConfig::kInitialEnemySpawnInterval),
      nextBossScore_(GameConfig::kInitialBossScore),
      comboCount_(0),
      comboTimer_(0),
      lastKillBonus_(0),
      currentStage_(0),
      bossSpawnedForStage_(false),
      stageBannerTimer_(0),
      stageBannerIndex_(-1)
{
}

// resetForNewGame 只重置“本局会变化的数据”，
// 但保留 bestScore_，因为最高分属于跨局记录。
void GameSession::resetForNewGame()
{
    // 重新开始时保留 bestScore_，因为它属于跨局数据。
    state_ = GameState::Playing;
    frameCount_ = 0;
    score_ = 0;
    enemySpawnInterval_ = GameConfig::kInitialEnemySpawnInterval;
    nextBossScore_ = GameConfig::kInitialBossScore;
    comboCount_ = 0;
    comboTimer_ = 0;
    lastKillBonus_ = 0;
    currentStage_ = 0;
    bossSpawnedForStage_ = false;
    stageBannerTimer_ = 0;
    stageBannerIndex_ = -1;
}

// advanceFrame 是对局计时器的核心入口。
// 主循环每跑一帧都调用它一次，让所有基于帧数的系统都能同步推进。
void GameSession::advanceFrame()
{
    ++frameCount_;
    if (comboTimer_ > 0) {
        --comboTimer_;
        if (comboTimer_ == 0) {
            comboCount_ = 0;
            lastKillBonus_ = 0;
        }
    }

    if (stageBannerTimer_ > 0) {
        --stageBannerTimer_;
        if (stageBannerTimer_ == 0) {
            stageBannerIndex_ = -1;
        }
    }
}

// recordScore 适合处理那些“直接加分”的场景。
// 当前项目里主要得分来自击杀，所以更多时候会用 registerKill。
void GameSession::recordScore(int value)
{
    score_ += value;
}

// registerKill 把“击杀 + 连击奖励”的记分逻辑集中在一起。
// 这样以后如果想修改连击规则，只需要改这里。
void GameSession::registerKill(int baseScore)
{
    ++comboCount_;
    comboTimer_ = 150;
    lastKillBonus_ = comboCount_ > 1 ? (comboCount_ - 1) * 5 : 0;
    score_ += baseScore + lastKillBonus_;
}

// 游戏结束时统一更新最高分，再切换界面状态。
void GameSession::markGameOver()
{
    bestScore_ = (std::max)(bestScore_, score_);
    state_ = GameState::GameOver;
}

// updateDifficulty 让游戏随着时间推移逐渐变难。
// 它不直接增强敌人属性，而是简单地缩短刷怪间隔，属于很常见的轻量难度曲线方案。
void GameSession::updateDifficulty()
{
    // 每隔固定帧数缩短一次敌机刷新间隔，
    // 但保留一个下限，避免后期难度无限增大。
    if (frameCount_ % GameConfig::kDifficultyRampFrames == 0 &&
        enemySpawnInterval_ > GameConfig::kMinimumEnemySpawnInterval) {
        --enemySpawnInterval_;
    }
}

// 这个接口保留下来兼容旧结构。
// 当前更简单的轮次机制里，下一轮 Boss 门槛在 completeBossStage 里按当前分数重算。
void GameSession::advanceBossThreshold()
{
}

void GameSession::markBossSpawned()
{
    bossSpawnedForStage_ = true;
}

void GameSession::completeBossStage()
{
    stageBannerIndex_ = currentStage_;
    stageBannerTimer_ = 68;
    bossSpawnedForStage_ = false;
    ++currentStage_;

    if (currentStage_ >= GameConfig::kTotalStages) {
        bestScore_ = (std::max)(bestScore_, score_);
        state_ = GameState::Victory;
        return;
    }

    // 后几轮 Boss 的触发条件改得更直接一些：
    // 打完当前 Boss 后，只要再拿到一小段分数，就能遇到下一轮 Boss。
    nextBossScore_ = score_ + 120;
}

// 下面这批 getter / 判断函数的目的，是让 Game 读取对局状态时保持语义清晰。
// 比起直接暴露字段名，“shouldSpawnBoss”“isComboActive”这种接口更接近业务语言。
GameState GameSession::state() const
{
    return state_;
}

void GameSession::setState(GameState state)
{
    state_ = state;
}

int GameSession::frameCount() const
{
    return frameCount_;
}

int GameSession::score() const
{
    return score_;
}

int GameSession::bestScore() const
{
    return bestScore_;
}

int GameSession::enemySpawnInterval() const
{
    return enemySpawnInterval_;
}

int GameSession::nextBossScore() const
{
    return nextBossScore_;
}

int GameSession::comboCount() const
{
    return comboCount_;
}

int GameSession::comboTimer() const
{
    return comboTimer_;
}

int GameSession::lastKillBonus() const
{
    return lastKillBonus_;
}

int GameSession::currentStage() const
{
    return currentStage_;
}

int GameSession::stageBannerTimer() const
{
    return stageBannerTimer_;
}

int GameSession::totalStages() const
{
    return GameConfig::kTotalStages;
}

std::string GameSession::stageBannerText() const
{
    if (stageBannerIndex_ < 0 || stageBannerIndex_ >= GameConfig::kTotalStages) {
        return {};
    }

    return kStageBannerTexts[stageBannerIndex_];
}

bool GameSession::isComboActive() const
{
    return comboCount_ > 1 && comboTimer_ > 0;
}

bool GameSession::hasPendingStageBanner() const
{
    return stageBannerTimer_ > 0 && stageBannerIndex_ >= 0;
}

bool GameSession::hasMoreStages() const
{
    return currentStage_ < GameConfig::kTotalStages;
}

bool GameSession::bossSpawnedForStage() const
{
    return bossSpawnedForStage_;
}

bool GameSession::shouldSpawnEnemy() const
{
    // 用帧计数和间隔做整除判断，是 2D 小游戏里最常见的时间驱动方案。
    return hasMoreStages() && !bossSpawnedForStage_ && frameCount_ % enemySpawnInterval_ == 0;
}

bool GameSession::shouldSpawnBoss() const
{
    return hasMoreStages() && !bossSpawnedForStage_ && score_ >= nextBossScore_;
}
