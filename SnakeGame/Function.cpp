#include "Function.h"
#include <unordered_set>
#include <sstream>
#include "Common.h"
using namespace std;

string coordToStr(int x, int y) {
    stringstream ss;
    ss << x << "," << y;
    return ss.str();
}

//保证食物障碍和蛇互不重合
bool isGenerateReasonable() {
    unordered_set<string> coordinates;
    string foodCoord = coordToStr(food.x, food.y);
    coordinates.insert(foodCoord);

    if (index == COMMON) {
        for (int i = 0; i < 5; i++) {
            string coord = coordToStr(barriers.common[i].x, barriers.common[i].y);
            if (coordinates.count(coord)) return false;
            coordinates.insert(coord);
        }
    }
    else if (index == DIFFICULT) {
        for (int i = 0; i < 10; i++) {
            string coord = coordToStr(barriers.difficult[i].x, barriers.difficult[i].y);
            if (coordinates.count(coord)) return false;
            coordinates.insert(coord);
        }
    }
    else {
        string coord = coordToStr(barriers.simple.x, barriers.simple.y);
        if (coordinates.count(coord)) return false;
        coordinates.insert(coord);
    }

    snakeNode* snakeNodes = snake.getsnake();
    for (int i = 0; i < snake.getLength(); i++) {
        string coord = coordToStr(snakeNodes[i].x, snakeNodes[i].y);
        if (coordinates.count(coord)) return false;
    }
    return true;
}

//检测是否吃到食物
bool isEatFood() {
    snakeNode head = snake.getHeadNode();
    if (head.x == food.x && head.y == food.y) {
        food.isExist = false;
        foodEaten++;
        return true;
    }
    return false;
}

//计算合适的游戏速度
int getCurrentDelay() {
    int speedLevel = foodEaten / speedIncreaseInterval;
    int currentDelay = baseDelay - speedLevel * 10;
    return currentDelay < minDelay ? minDelay : currentDelay;
}

//检测是否撞上障碍
bool isCrashToBarrier() {
    snakeNode head = snake.getHeadNode();
    if (index == SIMPLE) {
        return (head.x == barriers.simple.x && head.y == barriers.simple.y);
    }
    else if (index == COMMON) {
        for (int i = 0; i < 5; i++) {
            if (head.x == barriers.common[i].x && head.y == barriers.common[i].y) return true;
        }
    }
    else {
        for (int i = 0; i < 10; i++) {
            if (head.x == barriers.difficult[i].x && head.y == barriers.difficult[i].y) return true;
        }
    }
    return false;
}

//初始化游戏
void initGame() {
    snake.reset();
    foodEaten = 0;
    generate();
}

//判断是否结束游戏
bool isGameOver() {
    return snake.isCrashToItself() || snake.isCrashToWall() || isCrashToBarrier();
}

//按难度生成障碍
Barrier generateBarrier(difficulty index) {
    return Barrier(index);
}

//生成食物
Food generateFood() {
    return Food();
}

//生成合理位置的食物和障碍
void generate() {
    bool isValid = false;
    while (!isValid) {
        barriers.reset(index);
        food.reset();
        isValid = isGenerateReasonable();
    }
    food.isExist = true;
}

//控制蛇的移动
void move() {
    switch (snake.getOnto()) {
    case UP: snake.move_up(); break;
    case DOWN: snake.move_down(); break;
    case LEFT: snake.move_left(); break;
    case RIGHT: snake.move_right(); break;
    }
}