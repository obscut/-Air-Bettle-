#include "Battlefield.h"
#include "GameConfig.h"
#include <algorithm>
#include <cstdlib>

// reset 用来清空“当前这一局”里所有战场对象。
// 它不碰分数和菜单状态，只负责把战场恢复为干净状态。
void Battlefield::reset()
{
    playerBullets_.clear();
    enemyBullets_.clear();
    enemies_.clear();
    powerUps_.clear();
    explosions_.clear();
}

// 这一组 getter 的意义，不是为了偷懒暴露成员，
// 而是让 Game 可以统一遍历对象，同时仍然由 Battlefield 保持容器所有权。
std::vector<Bullet>& Battlefield::playerBullets()
{
    return playerBullets_;
}

std::vector<Bullet>& Battlefield::enemyBullets()
{
    return enemyBullets_;
}

std::vector<std::unique_ptr<EnemyBase>>& Battlefield::enemies()
{
    return enemies_;
}

std::vector<std::unique_ptr<PowerUpBase>>& Battlefield::powerUps()
{
    return powerUps_;
}

std::vector<Explosion>& Battlefield::explosions()
{
    return explosions_;
}

// const 版本 getter 主要给渲染流程使用。
// 绘制阶段只读不改，用 const 更能表达意图。
const std::vector<Bullet>& Battlefield::playerBullets() const
{
    return playerBullets_;
}

const std::vector<Bullet>& Battlefield::enemyBullets() const
{
    return enemyBullets_;
}

const std::vector<std::unique_ptr<EnemyBase>>& Battlefield::enemies() const
{
    return enemies_;
}

const std::vector<std::unique_ptr<PowerUpBase>>& Battlefield::powerUps() const
{
    return powerUps_;
}

const std::vector<Explosion>& Battlefield::explosions() const
{
    return explosions_;
}

// 玩家一次开火可能产生多颗子弹，所以这里直接批量插入。
// 这样 Game 无需关心子弹数量，只负责把“这次开火结果”交给 Battlefield。
void Battlefield::addPlayerBullets(const std::vector<Bullet>& bullets)
{
    playerBullets_.insert(playerBullets_.end(), bullets.begin(), bullets.end());
}

// spawnEnemy 封装普通敌机的出生规则：
// 随机横坐标、随机下落速度、固定从屏幕上方进入。
void Battlefield::spawnEnemy()
{
    const int minX = 10;
    const int maxX = (std::max)(minX, GameConfig::kWidth - GameConfig::kEnemyWidth - 10);
    const float x = static_cast<float>(minX + std::rand() % (maxX - minX + 1));
    const float speed = 2.1f + static_cast<float>(std::rand() % 4) * 0.55f;
    enemies_.push_back(std::make_unique<Enemy>(x, -50.0f, speed));
}

// spawnBoss 负责生成 Boss，同时立刻附赠一个大爆炸特效作为登场演出。
void Battlefield::spawnBoss(int stageIndex)
{
    // Boss 出场时顺带附带一个大爆炸，营造压迫感。
    const int safeIndex = stageIndex < 0 ? 0 :
        (stageIndex >= GameConfig::kTotalStages ? GameConfig::kTotalStages - 1 : stageIndex);
    const float bossWidth = static_cast<float>(GameConfig::kBossWidths[safeIndex]);
    const float bossSpawnX = (GameConfig::kWidth - bossWidth) * 0.5f;
    enemies_.push_back(std::make_unique<BossPlane>(bossSpawnX, -120.0f, safeIndex));
    explosions_.emplace_back(GameConfig::kWidth * 0.5f, 60.0f, true);
}

// spawnPowerUp 决定“是否掉落”和“掉什么”。
// 这个逻辑集中在 Battlefield，能避免 Game 的碰撞代码里塞太多随机细节。
void Battlefield::spawnPowerUp(float x, float y, bool guaranteed)
{
    // guaranteed 常用于 Boss 掉落，确保奖励感；
    // 普通敌机则按概率掉落，避免道具过多破坏节奏。
    if (!guaranteed && std::rand() % 100 >= 28) {
        return;
    }

    if (std::rand() % 2 == 0) {
        powerUps_.push_back(std::make_unique<HealPowerUp>(x, y));
    } else {
        powerUps_.push_back(std::make_unique<RapidFirePowerUp>(x, y));
    }
}

// hasActiveBoss 用来告诉外部：当前战场里是否还有活着的 Boss。
// Game 会据此决定要不要暂停普通刷怪节奏。
bool Battlefield::hasActiveBoss() const
{
    for (const auto& enemy : enemies_) {
        if (enemy->isActive() && enemy->isBoss()) {
            return true;
        }
    }
    return false;
}

// updateEntities 统一推动所有战场对象前进一步。
// 之所以把它们放在一起更新，是因为 Battlefield 天然就是“运行时对象调度中心”。
void Battlefield::updateEntities()
{
    // 这里是一个很典型的“组合 + 多态”用法：
    // Battlefield 拥有对象容器，但对象自己的更新逻辑仍由各自类负责。
    for (auto& bullet : playerBullets_) {
        bullet.update();
    }

    for (auto& bullet : enemyBullets_) {
        bullet.update();
    }

    for (auto& enemy : enemies_) {
        // 不同敌机会自动调用自己的 update / tryFire 实现，
        // 这就是多态在实际游戏逻辑中的落地位置。
        enemy->update();
        enemy->tryFire(enemyBullets_);
    }

    for (auto& powerUp : powerUps_) {
        powerUp->update();
    }

    for (auto& explosion : explosions_) {
        explosion.update();
    }
}

// cleanupInactive 负责把已经失效的对象真正从容器中删除。
// 采用 erase-remove 惯用法，是 C++ 里清理顺序容器的标准写法。
void Battlefield::cleanupInactive()
{
    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(), [](const std::unique_ptr<EnemyBase>& enemy) {
            return !enemy->isActive();
        }),
        enemies_.end());

    playerBullets_.erase(
        std::remove_if(playerBullets_.begin(), playerBullets_.end(), [](const Bullet& bullet) {
            return !bullet.isActive();
        }),
        playerBullets_.end());

    enemyBullets_.erase(
        std::remove_if(enemyBullets_.begin(), enemyBullets_.end(), [](const Bullet& bullet) {
            return !bullet.isActive();
        }),
        enemyBullets_.end());

    powerUps_.erase(
        std::remove_if(powerUps_.begin(), powerUps_.end(), [](const std::unique_ptr<PowerUpBase>& powerUp) {
            return !powerUp->isActive();
        }),
        powerUps_.end());

    explosions_.erase(
        std::remove_if(explosions_.begin(), explosions_.end(), [](const Explosion& explosion) {
            return !explosion.isActive();
        }),
        explosions_.end());
}

void Battlefield::prepareNextStage()
{
    playerBullets_.clear();
    enemyBullets_.clear();
    enemies_.clear();
    powerUps_.clear();
}
