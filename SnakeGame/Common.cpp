#include "Common.h"

Snake snake;
difficulty index = COMMON;
Food food;
Barrier barriers;
leaderboard lb;
GameState gameState = START_MENU;

Button startButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 - 80, 200, 50, "开始游戏", false };
Button difficultyButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 - 20, 200, 50, "调整难度", false };
Button rulesButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 + 40, 200, 50, "游戏规则", false };
Button recordsButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 + 100, 200, 50, "查看记录", false };
Button exitButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 + 160, 200, 50, "退出游戏", false };
Button backButton = { 50, HEIGHT - 70, 100, 40, "返回", false };
Button simpleButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 - 60, 200, 50, "简单模式", false };
Button commonButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2, 200, 50, "普通模式", false };
Button difficultButton = { TOTAL_WIDTH / 2 - 100, HEIGHT / 2 + 60, 200, 50, "困难模式", false };

int baseDelay = 150;
int minDelay = 50;
int speedIncreaseInterval = 5;
int foodEaten = 0;

PIMAGE img_menu;
PIMAGE img_headup;
PIMAGE img_headdown;
PIMAGE img_headleft;
PIMAGE img_headright;
PIMAGE img_tail;
PIMAGE img_barrier;
PIMAGE img_food;