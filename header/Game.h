#pragma once

#include "Battlefield.h"
#include "GameConfig.h"
#include "GameSession.h"
#include "PlayerPlane.h"

// Game 是项目的总控制器。
// 它不负责保存所有细节逻辑，而是把输入、更新、渲染串联起来，
// 再把具体工作分发给 GameSession、Battlefield 和 PlayerPlane。
class Game
{
public:
    Game();
    // run 是程序入口之后最核心的驱动函数，内部会启动完整主循环。
    void run();

private:
    // running_ 控制整个窗口生命周期。
    bool running_;
    // session_ 记录分数、帧数、Boss 阈值、当前界面状态等“对局信息”。
    GameSession session_;
    // battlefield_ 专门管理子弹、敌机、道具、爆炸等“战场对象”。
    Battlefield battlefield_;
    // player_ 是玩家飞机对象，负责自己的移动、受伤和开火逻辑。
    PlayerPlane player_;

    // 下面这些私有函数按照“初始化 -> 输入 -> 更新 -> 渲染”的思路拆开，
    // 让主循环结构更清晰，也更符合游戏程序的阅读习惯。
    void init();
    void reset();
    void processInput();
    void update();
    void draw() const;

    void updateMenu();
    void updatePlaying();
    void updateGameOver();
    void updateVictory();
    void drawMenu() const;
    void drawPlaying() const;
    void drawGameOver() const;
    void drawVictory() const;

    // 碰撞检测集中放在一个函数中，便于维护不同对象之间的交互规则。
    void handleCollisions();
    void drawBackground() const;
    void drawHud() const;
    void drawStageBanner() const;
};
