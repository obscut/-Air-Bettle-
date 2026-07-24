#include "Game.h"

// main 很简单，只做两件事：
// 1. 创建游戏总控制器；
// 2. 把程序执行权交给它。
int main()
{
    Game game;
    game.run();
    return 0;
}
