# 星火连击

这是一个使用 C++ 和 easyX 图形库编写的面向对象小游戏项目，包含以下内容：

- 玩家飞机移动、自动射击、连发增益与连击链系统
- 普通敌机与 Boss 战
- 子弹系统与碰撞判定
- 道具掉落系统
- 爆炸特效
- 可替换的外部图片素材与音效资源
- 分数、生命值、开始界面与游戏结束界面

## 目录结构

- `src`：所有 `.cpp` 实现文件
  - `main.cpp`：程序入口
  - `Game.cpp`：游戏控制与主循环
  - `Entity.cpp`：抽象基类实现
  - `GraphicsUtil.cpp`：透明贴图工具实现
  - `SpriteManager.cpp`：图片资源管理实现
  - `SoundManager.cpp`：音效管理实现
  - 其余如 `Bullet.cpp`、`Enemy.cpp`、`BossPlane.cpp`、`PlayerPlane.cpp` 等游戏逻辑实现文件
- `header`：所有 `.h` 头文件
  - `Game.h`、`Entity.h`、`GraphicsUtil.h`、`SpriteManager.h`、`SoundManager.h`
  - `Bullet.h`、`EnemyBase.h`、`Enemy.h`、`BossPlane.h`
  - `PowerUpBase.h`、`PowerUp.h`、`Explosion.h`、`PlayerPlane.h`
  - `GameSession.h`、`Battlefield.h`、`GameConfig.h`
- `build_mingw.bat`：MinGW easyX 编译脚本
- `air_battle.sln` / `air_battle.vcxproj`：Visual Studio 2022 工程
- `image`：图片资源目录
- `audio`：音效资源目录


## 操作方式

- `A` / `D` 或 `左` / `右`：移动
- `W` / `S` 或 `上` / `下`：移动
- `Enter`：开始游戏 / 重新开始
- `Esc`：退出游戏

## 玩法说明

- 玩家飞机会自动发射子弹
- 击毁普通敌机会累积分数
- 连续击毁敌机会进入 `Combo` 连击状态，获得链式加分和更强的视觉反馈
- 分数达到阶段阈值后会刷出 Boss
- 击毁敌机会概率掉落回血或连发道具
- 爆炸特效会在命中和击毁时播放
- 玩家生命值归零后游戏结束

## 面向对象设计体现

### 1. 封装

- `PlayerPlane` 把玩家飞机的生命值、射击冷却、连发时间、无敌时间等状态封装在类内部，并通过 `move()`、`takeDamage()`、`heal()`、`createBullets()` 等成员函数统一操作。
- `GameSession` 把分数、最高分、帧计数、敌机刷新间隔、Boss 出现阈值、连击系统等“对局数据”封装起来，外部不直接修改内部字段。
- `Battlefield` 把子弹、敌机、道具、爆炸等战场对象容器封装在一起，并提供 `spawnEnemy()`、`spawnBoss()`、`updateEntities()`、`cleanupInactive()` 等接口统一管理。
- `SpriteManager` 把图片资源加载、路径校验和缺失报错封装起来，其他类只需要获取贴图，不需要关心文件从哪里加载。

### 2. 继承

- `Entity` 是所有战场对象的基类，提供位置、尺寸、速度、激活状态和碰撞检测等公共能力。
- `PlayerPlane`、`Bullet`、`EnemyBase`、`PowerUpBase` 都继承自 `Entity`，复用了公共属性和基础行为。
- `Enemy` 和 `BossPlane` 继承自 `EnemyBase`，表示“敌机体系”中的不同类型。
- `HealPowerUp` 和 `RapidFirePowerUp` 继承自 `PowerUpBase`，表示“道具体系”中的不同功能道具。

### 3. 多态

- `Entity` 中定义了纯虚函数 `update()` 和 `draw()`，不同子类通过重写这两个函数实现各自的移动逻辑和绘制方式。
- `EnemyBase` 中定义了 `tryFire()`、`scoreValue()`、`contactDamage()`、`isBoss()` 等虚函数，普通敌机和 Boss 可以表现出不同的攻击方式和属性。
- `PowerUpBase` 中定义了纯虚函数 `apply(PlayerPlane& player)`，不同道具拾取后会触发不同效果。
- `Battlefield` 中通过 `std::vector<std::unique_ptr<EnemyBase>>` 和 `std::vector<std::unique_ptr<PowerUpBase>>` 存储基类指针，在统一遍历时自动调用子类自己的实现，这就是项目中最典型的多态应用。

### 4. 组合

- `Game` 没有把所有逻辑都写在一个类里，而是通过组合 `GameSession`、`Battlefield`、`PlayerPlane` 来完成完整游戏流程。
- 这种设计把“流程控制”“对局数据”“战场对象管理”“玩家行为”拆分开，类之间职责更清晰，也更方便后续扩展。
