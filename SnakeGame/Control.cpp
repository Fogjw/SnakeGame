#include "Control.h"
#pragma comment(lib, "winmm.lib")
#include <string>
#include "Function.h"
using namespace std;


//游戏中每次移动时的操作
void runGame() {
    keyControl();
    move();
    if (isGameOver()) {
        gameState = GAME_OVER;
        return;
    }
    if (isEatFood()) {
        snake.beLonger();
        food.isExist = false;
        generate();
    }
}

//键盘控制函数
void keyControl() {
    if (kbhit()) {
        int c = getch();
        switch (c) {
        case 'w': case 'W': if (snake.getOnto() != DOWN) snake.changeOnto(UP); break;
        case 'a': case 'A': if (snake.getOnto() != RIGHT) snake.changeOnto(LEFT); break;
        case 's': case 'S': if (snake.getOnto() != UP) snake.changeOnto(DOWN); break;
        case 'd': case 'D': if (snake.getOnto() != LEFT) snake.changeOnto(RIGHT); break;
        case 27: gameState = GAME_OVER; break;
        }
    }
}

//绘制按钮
void drawButton(Button btn) {
    setfillcolor(btn.hover ? EGERGB(100, 100, 200) : EGERGB(70, 70, 170));
    bar(btn.x, btn.y, btn.x + btn.width, btn.y + btn.height);
    setcolor(WHITE);
    setfont(20, 0, "宋体");
    int textWidth = textwidth(btn.text);
    int textHeight = textheight(btn.text);
    outtextxy(btn.x + (btn.width - textWidth) / 2,
        btn.y + (btn.height - textHeight) / 2, btn.text);
    rectangle(btn.x, btn.y, btn.x + btn.width, btn.y + btn.height);
}

//检测鼠标是否在按钮上
bool isMouseOverButton(int x, int y, Button btn) {
    return (x >= btn.x && x <= btn.x + btn.width &&
        y >= btn.y && y <= btn.y + btn.height);
}

// 绘制开始菜单
void handleStartMenu() {
    cleardevice();

    setfillcolor(GREEN);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);
    putimage(0, 0, img_menu);
    setcolor(YELLOW);
    setfont(48, 0, "宋体");
    outtextxy(TOTAL_WIDTH / 2 - 120, 100, "贪吃蛇游戏");

    drawButton(startButton);
    drawButton(difficultyButton);
    drawButton(rulesButton);
    drawButton(recordsButton);
    drawButton(exitButton);
}

//绘制难度选择页面
void handleDifficultySelect() {
    cleardevice();
    setfillcolor(GREEN);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);

    setcolor(YELLOW);
    setfont(60, 0, "宋体");
    outtextxy(TOTAL_WIDTH / 2 - 120, 100, "选择难度");

    setfont(20, 0, "宋体");
    string difficultyText = "当前难度: ";
    switch (index) {
    case SIMPLE: difficultyText += "简单"; break;
    case COMMON: difficultyText += "普通"; break;
    case DIFFICULT: difficultyText += "困难"; break;
    }
    outtextxy(TOTAL_WIDTH / 2 - 80, 200, difficultyText.c_str());

    drawButton(simpleButton);
    drawButton(commonButton);
    drawButton(difficultButton);
    drawButton(backButton);
}

//绘制查看记录页面 
void handleRecordsCheck() {
    cleardevice();
    setfillcolor(GREEN);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);

    setcolor(YELLOW);
    setfont(36, 0, "宋体");
    outtextxy(TOTAL_WIDTH / 2 - 100, 100, "最佳记录");

    char simpleInfo[50];
    char commonInfo[50];
    char difficultInfo[50];

    setfont(40, 0, "宋体");
    string difficultyText = "难度:";
    string simpleText = "简单";
    string commonText = "普通";
    string difficultText = "困难";
    string recordText = "纪录:";
    outtextxy(TOTAL_WIDTH / 2 - 250, 250, difficultyText.c_str());
    outtextxy(TOTAL_WIDTH / 2 - 250, 350, simpleText.c_str());
    outtextxy(TOTAL_WIDTH / 2 - 250, 450, commonText.c_str());
    outtextxy(TOTAL_WIDTH / 2 - 250, 550, difficultText.c_str());
    outtextxy(TOTAL_WIDTH / 2 + 100, 250, recordText.c_str());
    setcolor(YELLOW);
    sprintf(simpleInfo, "%d", lb.score_simple);
    outtextxy(TOTAL_WIDTH / 2 + 100, 350, simpleInfo);
    sprintf(commonInfo, "%d", lb.score_common);
    outtextxy(TOTAL_WIDTH / 2 + 100, 450, commonInfo);
    sprintf(difficultInfo, "%d", lb.score_difficult);
    outtextxy(TOTAL_WIDTH / 2 + 100, 550, difficultInfo);
    drawButton(backButton);
}

//绘制规则说明页面
void handleRulesScreen() {
    cleardevice();
    setfillcolor(GREEN);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);

    setcolor(YELLOW);
    setfont(36, 0, "宋体");
    outtextxy(TOTAL_WIDTH / 2 - 100, 50, "游戏规则");

    setcolor(WHITE);
    setfont(30, 0, "宋体");
    outtextxy(100, 120, "1. 使用WASD控制蛇的移动方向");
    outtextxy(100, 150, "2. 蛇头碰到墙壁、障碍物或自己的身体游戏结束");
    outtextxy(100, 180, "3. 吃到心形食物可以增加蛇的长度和分数");
    outtextxy(100, 210, "4. 随着吃到的食物增多，蛇的移动速度会逐渐加快");
    outtextxy(100, 240, "5. 不同难度下障碍物的数量不同：");
    outtextxy(130, 270, "- 简单：1个障碍物");
    outtextxy(130, 300, "- 普通：5个障碍物");
    outtextxy(130, 330, "- 困难：10个障碍物");
    outtextxy(100, 370, "按ESC键可以随时退出游戏");

    drawButton(backButton);
}

//绘制游戏画面
void DrawPicture() {
    cleardevice();
    setfillcolor(BLACK);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);

    // 绘制网格线
    setcolor(DARKGRAY);
    for (int y = 0; y <= HEIGHT; y += GRID_SIZE) line(0, y, WIDTH, y);
    for (int x = 0; x <= WIDTH; x += GRID_SIZE) line(x, 0, x, HEIGHT);

    // 绘制蛇
    snakeNode* snakeNodes = snake.getsnake();
    for (int i = 0; i < snake.getLength(); i++) {
        if (i == 0) {
            switch (snake.getOnto()) {
            case UP: putimage(snakeNodes[i].x, snakeNodes[i].y, img_headup); break;
            case DOWN: putimage(snakeNodes[i].x, snakeNodes[i].y, img_headdown); break;
            case LEFT: putimage(snakeNodes[i].x, snakeNodes[i].y, img_headleft); break;
            case RIGHT: putimage(snakeNodes[i].x, snakeNodes[i].y, img_headright); break;
            }
        }
        else {
            putimage(snakeNodes[i].x, snakeNodes[i].y, img_tail);
        }
    }

    // 绘制食物
    putimage(food.x, food.y, img_food);

    // 绘制障碍
    if (index == SIMPLE) {
        putimage(barriers.simple.x, barriers.simple.y, img_barrier);
    }
    else if (index == COMMON) {
        for (int i = 0; i < 5; i++) {
            putimage(barriers.common[i].x, barriers.common[i].y, img_barrier);
        }
    }
    else {
        for (int i = 0; i < 10; i++) {
            putimage(barriers.difficult[i].x, barriers.difficult[i].y, img_barrier);
        }
    }

    // 显示信息
    setcolor(WHITE);
    char score[50], speedInfo[50], difficultyInfo[50], recordInfo[50];
    sprintf(score, "分数: %d", 10 * (snake.getLength() - 3));
    outtextxy(10 + WIDTH, 10, score);

    int currentDelay = getCurrentDelay();
    int speedPercentage = (baseDelay - currentDelay) * 100 / (baseDelay - minDelay);
    sprintf(speedInfo, "速度: %d%%", speedPercentage);
    outtextxy(10 + WIDTH, 40, speedInfo);

    string difficultyText;
    switch (index) {
    case SIMPLE: difficultyText = "简单"; break;
    case COMMON: difficultyText = "普通"; break;
    case DIFFICULT: difficultyText = "困难"; break;
    }
    sprintf(difficultyInfo, "难度: %s", difficultyText.c_str());
    outtextxy(10 + WIDTH, 70, difficultyInfo);

    int record;
    switch (index) {
    case SIMPLE: record = lb.score_simple; break;
    case COMMON: record = lb.score_common; break;
    case DIFFICULT: record = lb.score_difficult; break;
    }
    setcolor(YELLOW);
    sprintf(recordInfo, "最高纪录: %d", record);
    outtextxy(10 + WIDTH, 100, recordInfo);

}

//绘制游戏结束画面
void DrawGameOver() {
    cleardevice();
    setfillcolor(GREEN);
    bar(0, 0, TOTAL_WIDTH, HEIGHT);

    setcolor(RED);
    setfont(60, 0, "宋体");
    outtextxy(TOTAL_WIDTH / 2 - 130, HEIGHT / 2 - 200, "游戏结束!");


    setfont(24, 0, "宋体");
    char score[50];
    int current_score = 10 * (snake.getLength() - 3);
    char recordInfo[50];

    switch (index) {
    case SIMPLE:
        if (current_score > lb.score_simple) {
            lb.score_simple = current_score;
            lb.saveToFile();
        }
        setcolor(WHITE);
        sprintf(score, "最终分数: %d", current_score);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2, score);
        setcolor(YELLOW);
        sprintf(recordInfo, "最高纪录: %d", lb.score_simple);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2 + 30, recordInfo);
        break;
    case COMMON: {
        if (current_score > lb.score_common) {
            lb.score_common = current_score;//更新记录 
            lb.saveToFile();
        }
        setcolor(WHITE);
        sprintf(score, "最终分数: %d", current_score);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2, score);
        setcolor(YELLOW);
        sprintf(recordInfo, "最高纪录: %d", lb.score_common);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2 + 30, recordInfo);
        break;
    }
    case DIFFICULT:
        if (current_score > lb.score_difficult) {
            lb.score_difficult = current_score;
            lb.saveToFile();
        }
        setcolor(WHITE);
        sprintf(score, "最终分数: %d", current_score);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2, score);
        setcolor(YELLOW);
        sprintf(recordInfo, "最高纪录: %d", lb.score_difficult);
        outtextxy(TOTAL_WIDTH / 2 - 80, HEIGHT / 2 + 30, recordInfo);
        break;
    }


    setcolor(WHITE);
    outtextxy(TOTAL_WIDTH / 2 - 120, HEIGHT / 2 + 80, "按空格键返回主菜单");

    if (kbhit() && getch() == ' ') {
        gameState = START_MENU;
    }
}

//播放背景音乐 
void play_bkmusic() {

    mciSendString(TEXT("open snakeMusic.mp3 alias bgm"), NULL, 0, NULL);

    mciSendString(TEXT("play bgm repeat"), NULL, 0, NULL);
}
