#include "Game.h"

#include "GraphicsUtil.h"
#include "SoundManager.h"
#include "SpriteManager.h"

#include <algorithm>
#include <ctime>
#include <string>
#include <tchar.h>
#include <windows.h>

namespace
{
using TCharString = std::basic_string<TCHAR>;

TCharString toTCharString(const std::string& text)
{
#ifdef UNICODE
    return TCharString(text.begin(), text.end());
#else
    return text;
#endif
}

// 这两个辅助函数专门用来计算“文本水平居中后的 x 坐标”。
// 分别提供 TCHAR 版本和 std::string 版本，是为了适配项目里两套文本来源。
int centerXForText(const TCHAR* text)
{
    return (GameConfig::kWidth - textwidth(text)) / 2;
}

int centerXForText(const std::string& text)
{
    const TCharString converted = toTCharString(text);
    return (GameConfig::kWidth - textwidth(converted.c_str())) / 2;
}
}

Game::Game()
    : running_(true),
      player_(GameConfig::kWidth, GameConfig::kHeight)
{
    // 随机数种子只需要初始化一次。
    // 后面的敌机出生位置、速度和道具掉落都会用到 rand()。
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

// run 是整个游戏生命周期的总入口。
// 它先初始化窗口和资源，再不断执行“输入 -> 更新 -> 绘制 -> 限帧”的经典循环。
void Game::run()
{
    init();

    // 经典游戏主循环：输入 -> 更新 -> 渲染 -> 控制帧率。
    while (running_) {
        processInput();
        update();
        draw();
        Sleep(GameConfig::kFrameDelayMs);
    }

    // 跳出主循环后，说明游戏准备完全退出，统一收尾图形资源。
    EndBatchDraw();
    closegraph();
}

// init 负责创建窗口并初始化资源管理器。
// 图片和音频都在这里准备好，后续主循环只消费资源，不再重复加载。
void Game::init()
{
    // 资源管理器在初始化阶段统一准备图片资源，
    // 这样后续各个实体类只需要向 SpriteManager 取图，不关心加载细节。
    initgraph(GameConfig::kWidth, GameConfig::kHeight);
    setbkcolor(RGB(8, 12, 28));
    cleardevice();
    SpriteManager::instance().initialize("image");
    SoundManager::instance().initialize("audio");
    BeginBatchDraw();//开启双缓冲减少闪烁
}

// reset 的用途是“开始新的一局”，不是“重启整个程序”。
// 因此它会保留窗口和资源，只重置对局相关状态。
void Game::reset()
{
    // reset 的职责是“重置一局”，
    // 所以这里会把流程数据、战场对象和玩家状态一起恢复。
    session_.resetForNewGame();
    battlefield_.reset();
    player_ = PlayerPlane(GameConfig::kWidth, GameConfig::kHeight);
}

// processInput 只处理输入，不直接推进游戏世界。
// 这种拆分能让主循环结构更清楚，也更接近游戏开发里的常见架构。
void Game::processInput()
{
    // Esc 是全局退出键，不受当前界面状态影响。
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        running_ = false;
        return;
    }

    // 只有在真正游戏进行中，方向键输入才会驱动玩家飞机移动。
    if (session_.state() == GameState::Playing) {
        int dx = 0;
        int dy = 0;

        // 这里把方向累积为 dx / dy，而不是直接改坐标，
        // 是为了把“输入采集”和“移动实现”分离开。
        if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) {
            dx -= 1;
        }
        if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
            dx += 1;
        }
        if ((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000)) {
            dy -= 1;
        }
        if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) {
            dy += 1;
        }

        player_.move(dx, dy);
    }

    // Enter 只在菜单和结算界面生效，用于开新局。
    // 这里用 0x0001 判断“本次按下事件”，避免按住 Enter 时连续重置。
    if (GetAsyncKeyState(VK_RETURN) & 0x0001) {
        if (session_.state() == GameState::Menu ||
            session_.state() == GameState::GameOver ||
            session_.state() == GameState::Victory) {
            reset();
        }
    }
}

// update 根据当前状态分发到不同界面的更新函数。
// 这样菜单、游戏中、结算界面的逻辑不会全挤在一个函数里。
void Game::update()
{
    switch (session_.state()) {
    case GameState::Menu:
        updateMenu();
        break;
    case GameState::Playing:
        updatePlaying();
        break;
    case GameState::GameOver:
        updateGameOver();
        break;
    case GameState::Victory:
        updateVictory();
        break;
    }
}

// draw 的结构和 update 对应：先清屏和画背景，再按状态绘制不同界面。
void Game::draw() const
{
    cleardevice();
    drawBackground();

    switch (session_.state()) {
    case GameState::Menu:
        drawMenu();
        break;
    case GameState::Playing:
        drawPlaying();
        break;
    case GameState::GameOver:
        drawGameOver();
        break;
    case GameState::Victory:
        drawVictory();
        break;
    }

    FlushBatchDraw();
}

// 当前菜单界面是静态的，所以暂时不需要额外更新逻辑。
void Game::updateMenu()
{
}

// updatePlaying 是实际战斗阶段的核心逻辑函数。
// 这一帧里几乎所有“会变化的东西”都在这里被推进。
void Game::updatePlaying()
{
    session_.advanceFrame();
    player_.update();

    // 玩家飞机负责决定“能不能开火”和“一次开几颗子弹”，
    // 战场只负责接收这些子弹，体现对象间的职责划分。
    // 自动开火放在这里处理，体现本项目“玩家持续射击”的玩法设定。
    if (player_.canFire()) {
        battlefield_.addPlayerBullets(player_.createBullets());
        player_.resetFireCooldown();
        SoundManager::instance().playShoot();
    }

    // 普通敌机和 Boss 互斥生成，避免 Boss 战期间画面过乱。
    // 如果当前没有 Boss，才允许普通敌机按节奏出现。
    if (!battlefield_.hasActiveBoss() && session_.shouldSpawnEnemy()) {
        battlefield_.spawnEnemy();
    }

    // 保留原来的刷分节奏：分数达到阈值时，再刷出当前关对应的 Boss。
    if (!battlefield_.hasActiveBoss() && session_.shouldSpawnBoss()) {
        battlefield_.spawnBoss(session_.currentStage());
        session_.markBossSpawned();
        SoundManager::instance().playBossWarning();
    }

    // 先更新难度，再让战场对象整体前进。
    session_.updateDifficulty();
    battlefield_.updateEntities();

    // 碰撞和清理放在所有对象 update 之后执行，
    // 这样同一帧内每个对象的位置都是最新的。
    handleCollisions();
    battlefield_.cleanupInactive();

    // 玩家死亡后在这里统一切到结算状态并播放音效。
    if (session_.state() == GameState::Playing && !player_.isActive()) {
        session_.markGameOver();
        SoundManager::instance().playGameOver();
    }
}

// 当前 GameOver 界面也是静态的，等待玩家按 Enter 或 Esc。
void Game::updateGameOver()
{
}

void Game::updateVictory()
{
}

// drawMenu 只负责菜单界面的视觉呈现。
// 它不修改任何游戏状态，所以被声明为 const。
void Game::drawMenu() const
{
    setbkmode(TRANSPARENT);
    settextcolor(RGB(235, 245, 255));

    LOGFONT titleFont;
    gettextstyle(&titleFont);
    titleFont.lfHeight = 42;
    _tcscpy_s(titleFont.lfFaceName, _T("Consolas"));
    titleFont.lfWeight = FW_BOLD;
    settextstyle(&titleFont);
    outtextxy(centerXForText(_T("Air Battle X")), 108, _T("Air Battle X"));

// 用一张玩家飞机图片作为菜单主视觉，让玩家一眼知道这是飞行射击游戏。
    const IMAGE& playerSprite = SpriteManager::instance().player();
    drawImageTransparent((GameConfig::kWidth - playerSprite.getwidth()) / 2, 198, playerSprite);

    LOGFONT bodyFont;
    gettextstyle(&bodyFont);
    bodyFont.lfHeight = 20;
    _tcscpy_s(bodyFont.lfFaceName, _T("Consolas"));
    settextstyle(&bodyFont);
    outtextxy(centerXForText(_T("Enter  Start Mission")), 318, _T("Enter  Start Mission"));
    outtextxy(centerXForText(_T("WASD / Arrows  Move")), 360, _T("WASD / Arrows  Move"));
    outtextxy(centerXForText(_T("4 Stages  4 Bosses  4 Backgrounds")), 402, _T("4 Stages  4 Bosses  4 Backgrounds"));
    outtextxy(centerXForText(_T("Clear All Boss Types To Win")), 444, _T("Clear All Boss Types To Win"));
    outtextxy(centerXForText(_T("Esc  Exit Game")), 486, _T("Esc  Exit Game"));
}

// drawPlaying 按图层顺序绘制战斗画面。
// 渲染顺序很重要，因为后画的对象会覆盖先画的对象。
void Game::drawPlaying() const
{
    // 渲染顺序也体现了“图层”概念：
    // 先画敌机和道具，再画子弹和爆炸，最后画玩家与 HUD。
    for (const auto& enemy : battlefield_.enemies()) {
        enemy->draw();
    }

    for (const auto& powerUp : battlefield_.powerUps()) {
        powerUp->draw();
    }

    for (const auto& bullet : battlefield_.playerBullets()) {
        bullet.draw();
    }

    for (const auto& bullet : battlefield_.enemyBullets()) {
        bullet.draw();
    }

    for (const auto& explosion : battlefield_.explosions()) {
        explosion.draw();
    }

    player_.draw();
    drawHud();
    drawStageBanner();
}

// drawGameOver 先复用战斗画面做背景，再叠加失败面板。
// 这种做法能保留“刚刚那局”的现场感。
void Game::drawGameOver() const
{
    drawPlaying();

    setbkmode(TRANSPARENT);
    setfillcolor(RGB(10, 16, 38));
    const int panelLeft = GameConfig::kWidth / 2 - 220;
    const int panelRight = GameConfig::kWidth / 2 + 220;
    solidrectangle(panelLeft, 160, panelRight, 520);
    setlinecolor(RGB(90, 180, 255));
    rectangle(panelLeft, 160, panelRight, 520);

    LOGFONT titleFont;
    gettextstyle(&titleFont);
    titleFont.lfHeight = 36;
    _tcscpy_s(titleFont.lfFaceName, _T("Consolas"));
    titleFont.lfWeight = FW_BOLD;
    settextstyle(&titleFont);
    settextcolor(RGB(255, 110, 110));
    outtextxy(centerXForText(_T("Mission Failed")), 205, _T("Mission Failed"));

    LOGFONT bodyFont;
    gettextstyle(&bodyFont);
    bodyFont.lfHeight = 22;
    _tcscpy_s(bodyFont.lfFaceName, _T("Consolas"));
    settextstyle(&bodyFont);
    settextcolor(RGB(225, 238, 250));

    const TCharString scoreText = toTCharString("Score: " + std::to_string(session_.score()));
    const TCharString bestText = toTCharString("Best : " + std::to_string(session_.bestScore()));
    outtextxy(centerXForText(scoreText.c_str()), 300, scoreText.c_str());
    outtextxy(centerXForText(bestText.c_str()), 340, bestText.c_str());
    outtextxy(centerXForText(_T("Press Enter To Retry")), 405, _T("Press Enter To Retry"));
    outtextxy(centerXForText(_T("Press Esc To Exit")), 445, _T("Press Esc To Exit"));
}

void Game::drawVictory() const
{
    drawPlaying();

    setbkmode(TRANSPARENT);
    setfillcolor(RGB(8, 24, 30));
    const int panelLeft = GameConfig::kWidth / 2 - 240;
    const int panelRight = GameConfig::kWidth / 2 + 240;
    solidrectangle(panelLeft, 150, panelRight, 540);
    setlinecolor(RGB(120, 255, 180));
    rectangle(panelLeft, 150, panelRight, 540);

    LOGFONT titleFont;
    gettextstyle(&titleFont);
    titleFont.lfHeight = 38;
    _tcscpy_s(titleFont.lfFaceName, _T("Consolas"));
    titleFont.lfWeight = FW_BOLD;
    settextstyle(&titleFont);
    settextcolor(RGB(120, 255, 180));
    outtextxy(centerXForText(_T("Final Victory")), 210, _T("Final Victory"));

    LOGFONT bodyFont;
    gettextstyle(&bodyFont);
    bodyFont.lfHeight = 22;
    _tcscpy_s(bodyFont.lfFaceName, _T("Consolas"));
    settextstyle(&bodyFont);
    settextcolor(RGB(225, 238, 250));

    const TCharString scoreText = toTCharString("Score: " + std::to_string(session_.score()));
    const TCharString bestText = toTCharString("Best : " + std::to_string(session_.bestScore()));
    outtextxy(centerXForText(_T("All 4 Boss Types Defeated")), 292, _T("All 4 Boss Types Defeated"));
    outtextxy(centerXForText(scoreText.c_str()), 342, scoreText.c_str());
    outtextxy(centerXForText(bestText.c_str()), 382, bestText.c_str());
    outtextxy(centerXForText(_T("Press Enter To Replay")), 442, _T("Press Enter To Replay"));
    outtextxy(centerXForText(_T("Press Esc To Exit")), 480, _T("Press Esc To Exit"));
}

// handleCollisions 集中维护所有“对象之间发生接触后会怎样”的规则。
// 这是项目里最像“游戏判定中心”的地方。
void Game::handleCollisions()
{
    // 玩家子弹 -> 敌机：负责击中、扣血、得分、掉落和爆炸。
    for (auto& bullet : battlefield_.playerBullets()) {
        if (!bullet.isActive()) {
            continue;
        }

        for (auto& enemy : battlefield_.enemies()) {
            if (!enemy->isActive()) {
                continue;
            }

            if (bullet.intersects(*enemy)) {
                // 子弹打中敌机后先让子弹失效，避免一颗子弹连续穿透多个目标。
                bullet.deactivate();
                const bool killedBoss = enemy->isBoss();
                enemy->takeHit(bullet.damage());

                // 只有敌机血量真的归零后，才触发击杀得分、掉落和大爆炸等后续奖励。
                if (!enemy->isActive()) {
                    session_.registerKill(enemy->scoreValue());
                    battlefield_.explosions().emplace_back(enemy->centerX(), enemy->centerY(), enemy->isBoss());
                    battlefield_.spawnPowerUp(enemy->centerX() - GameConfig::kPowerUpSize * 0.5f,
                                              enemy->centerY() - GameConfig::kPowerUpSize * 0.5f,
                                              enemy->isBoss());
                    SoundManager::instance().playHit();
                    if (killedBoss) {
                        SoundManager::instance().playExplosionBoss();
                        session_.completeBossStage();
                    } else {
                        SoundManager::instance().playExplosionSmall();
                    }
                }
                break;
            }
        }
    }

    // 敌方子弹 -> 玩家：命中后只处理玩家受伤和受击特效。
    // 玩家和敌方子弹的碰撞单独处理，
    // 因为这一类碰撞不会涉及敌机掉落或击杀计分。
    for (auto& bullet : battlefield_.enemyBullets()) {
        if (bullet.isActive() && bullet.intersects(player_)) {
            bullet.deactivate();
            player_.takeDamage(bullet.damage());
            battlefield_.explosions().emplace_back(player_.centerX(), player_.centerY(), false);
            SoundManager::instance().playHit();
            SoundManager::instance().playExplosionSmall();
        }
    }

    // 敌机本体 -> 玩家：体现不同敌机的接触伤害差异。
    // 敌机本体撞到玩家时，本质上是另一种碰撞伤害来源。
    for (auto& enemy : battlefield_.enemies()) {
        if (!enemy->isActive()) {
            continue;
        }

        if (enemy->intersects(player_)) {
            const bool canDamagePlayer = !player_.isInvincible();
            player_.takeDamage(enemy->contactDamage());
            if (canDamagePlayer) {
                battlefield_.explosions().emplace_back(enemy->centerX(), enemy->centerY(), enemy->isBoss());
                SoundManager::instance().playHit();
                SoundManager::instance().playExplosionSmall();
            }
            if (enemy->isBoss()) {
                continue;
            }

            enemy->deactivate();
            // 普通敌机飞出底部也会给玩家一点惩罚，
            // 目的是提醒玩家不能完全放任漏怪。
        } else if (!enemy->isBoss() && enemy->top() > GameConfig::kHeight) {
            enemy->deactivate();
            player_.takeDamage(1);
        }
    }

    // 道具 -> 玩家：具体效果通过 PowerUpBase::apply 的多态分发。
    for (auto& powerUp : battlefield_.powerUps()) {
        if (powerUp->isActive() && powerUp->intersects(player_)) {
            powerUp->apply(player_);
            powerUp->deactivate();
            battlefield_.explosions().emplace_back(powerUp->centerX(), powerUp->centerY(), false);
            SoundManager::instance().playPowerUp();
        }
    }
}

// drawBackground 负责背景图、星空和赛道线的动态装饰。
// 它既提供空间感，也通过连击状态让背景跟着“燃”起来。
void Game::drawBackground() const
{
    putimage(0, 0, &SpriteManager::instance().background(session_.currentStage()));
    const bool comboActive = session_.isComboActive();
    const int comboGlow = comboActive ? (std::min)(session_.comboCount(), 6) * 12 : 0;

    // 用简单的数学规律生成星点位置，比存一大堆粒子对象更轻量。
    for (int i = 0; i < 70; ++i) {
        const int starX = (i * 61) % GameConfig::kWidth;
        const int starY = (i * 83 + session_.frameCount() * ((i % 4) + 1)) % GameConfig::kHeight;
        const int light = 170 + (i % 4) * 18;
        putpixel(starX, starY, RGB(light, (std::min)(light + comboGlow, 255), 255));
    }

    setlinecolor(comboActive ? RGB(80, 110 + comboGlow, 150 + comboGlow) : RGB(18, 48, 84));
    const int leftLane = GameConfig::kWidth / 5;
    const int rightLane = GameConfig::kWidth - leftLane;
    for (int i = 0; i < 6; ++i) {
        const int offset = (session_.frameCount() * 8 + i * 120) % (GameConfig::kHeight + 120);
        line(leftLane - 30, offset - 100, leftLane, offset);
        line(rightLane + 30, offset - 100, rightLane, offset);
    }
}

// drawHud 只显示信息，不改游戏数据。
// 它把 GameSession 和 PlayerPlane 里的状态翻译成玩家能看懂的界面文字。
void Game::drawHud() const
{
    // HUD 的数据全部来自 GameSession 和 PlayerPlane，
    // 这样显示层不直接依赖敌机或道具的内部实现。
    setbkmode(TRANSPARENT);
    settextcolor(RGB(220, 240, 255));

    LOGFONT font;
    gettextstyle(&font);
    font.lfHeight = 20;
    _tcscpy_s(font.lfFaceName, _T("Consolas"));
    settextstyle(&font);

    const TCharString scoreText = toTCharString("Score: " + std::to_string(session_.score()));
    const TCharString hpText = toTCharString("HP: " + std::to_string(player_.hp()));
    const int displayStage = (std::min)(session_.currentStage() + 1, session_.totalStages());
    const TCharString stageText = toTCharString("Stage: " + std::to_string(displayStage) + "/" + std::to_string(session_.totalStages()));
    const TCharString bossText = session_.state() == GameState::Victory
        ? toTCharString("Bosses Cleared: 4/4")
        : toTCharString("Next Boss: " + std::to_string((std::max)(session_.nextBossScore() - session_.score(), 0)));
    outtextxy(14, 12, scoreText.c_str());
    outtextxy(14, 40, hpText.c_str());
    outtextxy(14, 68, stageText.c_str());
    outtextxy(14, 96, bossText.c_str());

    // 连击激活时额外显示连击数和奖励分，让玩家明确感知自己的高光状态。
    if (session_.isComboActive()) {
        settextcolor(RGB(255, 210, 90));
        const TCharString comboText = toTCharString("Combo x" + std::to_string(session_.comboCount()));
        const TCharString bonusText = toTCharString("Chain Bonus +" + std::to_string(session_.lastKillBonus()));
        outtextxy(14, 124, comboText.c_str());
        outtextxy(14, 152, bonusText.c_str());

        LOGFONT comboFont;
        gettextstyle(&comboFont);
        comboFont.lfHeight = 26;
        _tcscpy_s(comboFont.lfFaceName, _T("Consolas"));
        comboFont.lfWeight = FW_BOLD;
        settextstyle(&comboFont);
        outtextxy(GameConfig::kWidth - textwidth(_T("HYPER CHAIN")) - 24, 20, _T("HYPER CHAIN"));

        LOGFONT normalFont;
        gettextstyle(&normalFont);
        normalFont.lfHeight = 20;
        _tcscpy_s(normalFont.lfFaceName, _T("Consolas"));
        settextstyle(&normalFont);
    }

    // 连发剩余时间用秒做近似显示，比直接显示帧数更符合玩家直觉。
    if (player_.isRapidFireActive()) {
        const TCharString rapidText = toTCharString("RapidFire: " + std::to_string(player_.rapidFireTimer() / 60 + 1) + "s");
        settextcolor(RGB(255, 215, 90));
        outtextxy(14, session_.isComboActive() ? 180 : 124, rapidText.c_str());
    }
}

void Game::drawStageBanner() const
{
    if (!session_.hasPendingStageBanner()) {
        return;
    }

    const std::string text = session_.stageBannerText();
    if (text.empty()) {
        return;
    }
    const TCharString bannerText = toTCharString(text);

    const int timer = session_.stageBannerTimer();
    const int pulse = (std::min)(timer, 68);
    const int emphasis = (std::min)(255, 110 + pulse * 2);
    const int bannerY = 192;
    const int centerX = GameConfig::kWidth / 2;

    setbkmode(TRANSPARENT);

    // 先画一层短暂爆发的能量环和速度线，让过关提示更有冲击感。
    setlinecolor(RGB(255, 220, 120));
    circle(centerX, bannerY + 8, 44 + pulse);
    setlinecolor(RGB(90, 220, 255));
    circle(centerX, bannerY + 8, 24 + pulse / 2);

    setlinecolor(RGB(255, 170, 90));
    line(centerX - 240 - pulse * 2, bannerY + 8, centerX - 70, bannerY + 8);
    line(centerX + 70, bannerY + 8, centerX + 240 + pulse * 2, bannerY + 8);
    line(centerX - 180 - pulse, bannerY - 24, centerX - 40, bannerY - 4);
    line(centerX + 40, bannerY - 4, centerX + 180 + pulse, bannerY - 24);

    LOGFONT bannerFont;
    gettextstyle(&bannerFont);
    bannerFont.lfHeight = 40 + pulse / 7;
    _tcscpy_s(bannerFont.lfFaceName, _T("Consolas"));
    bannerFont.lfWeight = FW_BOLD;
    settextstyle(&bannerFont);
    settextcolor(RGB(255, emphasis, 120));
    outtextxy(centerXForText(bannerText.c_str()), bannerY, bannerText.c_str());

    LOGFONT subFont;
    gettextstyle(&subFont);
    subFont.lfHeight = 18;
    _tcscpy_s(subFont.lfFaceName, _T("Consolas"));
    settextstyle(&subFont);
    settextcolor(RGB(180, 245, 255));
    outtextxy(centerXForText(_T("Stage Cleared")), bannerY + 42, _T("Stage Cleared"));
}
