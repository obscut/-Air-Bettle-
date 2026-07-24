#pragma once

#include "BossPlane.h"
#include "Bullet.h"
#include "Enemy.h"
#include "EnemyBase.h"
#include "Explosion.h"
#include "PowerUp.h"

#include <memory>
#include <vector>

class Battlefield
{
    // Battlefield 只关心“战场对象”本身，
    // 例如子弹、敌机、道具、爆炸，不负责菜单状态和总分。
    std::vector<Bullet> playerBullets_;
    std::vector<Bullet> enemyBullets_;
    std::vector<std::unique_ptr<EnemyBase>> enemies_;
    std::vector<std::unique_ptr<PowerUpBase>> powerUps_;
    std::vector<Explosion> explosions_;

public:
    // 新开一局时清空所有运行时对象。
    void reset();

    // 这些 getter 把容器的访问权限集中管理起来，
    // 让 Game 控制器可以读取和遍历对象，但容器本身仍由 Battlefield 持有。
    std::vector<Bullet>& playerBullets();
    std::vector<Bullet>& enemyBullets();
    std::vector<std::unique_ptr<EnemyBase>>& enemies();
    std::vector<std::unique_ptr<PowerUpBase>>& powerUps();
    std::vector<Explosion>& explosions();

    const std::vector<Bullet>& playerBullets() const;
    const std::vector<Bullet>& enemyBullets() const;
    const std::vector<std::unique_ptr<EnemyBase>>& enemies() const;
    const std::vector<std::unique_ptr<PowerUpBase>>& powerUps() const;
    const std::vector<Explosion>& explosions() const;

    // 把玩家一次开火产生的多颗子弹整体压入战场。
    void addPlayerBullets(const std::vector<Bullet>& bullets);
    // 下面这几个接口把创建对象的细节封装起来，
    // Game 控制器只需要表达“何时生成”，不用关心“怎么生成”。
    void spawnEnemy();
    void spawnBoss(int stageIndex);
    void spawnPowerUp(float x, float y, bool guaranteed);
    // hasActiveBoss 用来控制刷怪节奏，避免 Boss 和普通敌机大规模混杂。
    bool hasActiveBoss() const;
    // 统一驱动所有战场对象的 update，多态在这里被真正使用起来。
    void updateEntities();
    // 把已经失效的对象统一从容器中删除，避免主循环里到处写 erase/remove。
    void cleanupInactive();
    // 进入下一关前清空上一关残留的敌弹和普通对象，保留特效即可。
    void prepareNextStage();
};
