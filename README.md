# SnakeGame

一个基于 C++ 与 [EGE 图形库](https://xege.org) 开发的贪吃蛇小游戏，支持背景音乐、三档难度与分难度最高纪录。

[![language](https://img.shields.io/badge/language-C%2B%2B-blue)]() [![platform](https://img.shields.io/badge/platform-Windows-green)]() [![library](https://img.shields.io/badge/library-EGE-orange)](https://xege.org)

## 功能特性

- 完整的菜单界面：开始游戏、难度选择、游戏规则、查看记录、退出
- 三档难度，障碍物数量随难度变化：
  - 简单：1 个障碍物
  - 普通：5 个障碍物
  - 困难：10 个障碍物
- 随机生成与蛇身不重叠的食物与障碍物
- 游戏开始自动播放背景音乐
- 实时计分与速度显示：
  - 得分 = 10 ×（蛇身长度 − 3）
  - 蛇的移动速度随吃食数量逐渐加快
- 分难度记录最高分，可在"查看记录"页查看
- 蛇头随移动方向切换四向贴图，食物、障碍物、背景均为独立图片素材
- 帧率稳定在 60 FPS（`delay_fps(60)`）

## 环境要求

| 依赖 | 说明 |
| --- | --- |
| 操作系统 | Windows |
| 开发环境 | Visual Studio 2022（工具集 v143），项目为 `.sln` / `.vcxproj` 工程，支持 Win32 / x64 |
| 图形库 | EGE（Easy Graphics Engine），需安装并配置包含目录与库目录 |
| 音频库 | Windows Multimedia API（`winmm.lib`） |

## 编译运行

1. 安装 [EGE 图形库](https://xege.org) 并完成 Visual Studio 环境配置。
2. 用 Visual Studio 打开 `SnakeGame.sln`。
3. 在项目属性中配置 EGE 库：
   - C/C++ → 常规 → 附加包含目录：添加 EGE 的 `include` 目录
   - 链接器 → 常规 → 附加库目录：添加 EGE 的 `lib` 目录
   - 链接器 → 输入 → 附加依赖项：添加 `libgraphics64.a`（或按 EGE 版本对应库名）与 `winmm.lib`
4. 将游戏所需的图片与音频资源放置到可执行文件所在目录（资源清单见下文）。
5. 生成解决方案并运行。

> 提示：EGE 官方提供了面向 Visual Studio 的一键配置脚本，安装后可参考其说明快速接入本项目。

## 操作说明

| 操作 | 说明 |
| --- | --- |
| `W` / `A` / `S` / `D` | 控制蛇向上 / 左 / 下 / 右移动（大小写均可，禁止原地掉头） |
| `Esc` | 结束当前对局 |
| 鼠标左键 | 点击菜单、按钮（开始、难度、规则、记录、退出等） |

## 游戏规则

1. 使用 WASD 控制蛇的移动方向。
2. 蛇头撞到墙壁、障碍物或自身身体时，游戏结束。
3. 吃到食物后，蛇身长度与分数增加。
4. 随着吃到的食物增多，蛇的移动速度会逐渐加快。
5. 不同难度下的障碍物数量不同：
   - 简单：1 个障碍物
   - 普通：5 个障碍物
   - 困难：10 个障碍物
6. 对局中按 `Esc` 可随时结束游戏。

## 目录结构

```
SnakeGame/
├── SnakeGame.cpp          # 程序入口，游戏状态机与主循环
├── Function.h / .cpp      # 游戏逻辑（初始化、生成、移动、碰撞判定）
├── Control.h / .cpp       # 界面绘制与键盘控制
├── Common.h / .cpp        # 全局变量声明与定义
├── Snake.h / .cpp         # 蛇的数据结构与移动逻辑
├── Object.h / .cpp        # 食物（Food）与障碍物（Barrier）
├── Enum.h                 # 方向、难度、游戏状态枚举
├── Macro.h                # 窗口尺寸、网格等宏定义
├── Leaderboard.h          # 分难度最高分纪录
├── Botton.h               # 按钮（Button）结构定义
├── SnakeGame.sln          # Visual Studio 解决方案
├── SnakeGame.vcxproj      # Visual Studio 工程文件
└── 资源文件                 # 图片 / 音频素材（见下文）
```

## 资源说明

程序运行时依赖以下资源文件，需放置到可执行文件所在目录：

| 资源文件 | 用途 |
| --- | --- |
| `picture.png` | 主菜单背景图 |
| `wall.png` | 障碍物贴图 |
| `snakeHeadUp.png` / `snakeHeadDown.png` / `snakeHeadLeft.png` / `snakeHeadRight.png` | 蛇头四方向贴图 |
| `snakeTail.png` | 蛇身贴图 |
| `china.png` | 食物贴图 |
| 背景音乐文件 | 由 `play_bkmusic()` 播放，需自行准备 |

> 注意：图片资源是否随仓库一同提供，请以仓库实际内容为准；音乐文件未包含在源码工程中，运行前请自备。

## 注意事项

- 源码中的注释与中文字符串采用 GBK 编码，在 Visual Studio 下可正常显示，在其他编辑器中如出现乱码属正常现象。
- 本项目为学习/练习用途的入门级小游戏，代码结构简单，适合作为 C++ 图形编程的参考示例。
