#include <iostream>
#include "Function.h"
#include "Control.h"
#include "Enum.h"
#include "Common.h"

using namespace std;

int main() {
    srand((unsigned int)time(nullptr));
    setinitmode(0);
    initgraph(TOTAL_WIDTH, HEIGHT);
    setcaption("贪吃蛇游戏");
    setbkmode(TRANSPARENT);

    img_menu = newimage();
    img_barrier = newimage();
    img_headup = newimage();
    img_headdown = newimage();
    img_headleft = newimage();
    img_headright = newimage();
    img_tail = newimage();
    img_food = newimage();
    getimage(img_menu, "picture.png");
    getimage(img_barrier, "wall.png");
    getimage(img_headup, "snakeHeadUp.png");
    getimage(img_headdown, "snakeHeadDown.png");
    getimage(img_headleft, "snakeHeadLeft.png");
    getimage(img_headright, "snakeHeadRight.png");
    getimage(img_tail, "snakeTail.png");
    getimage(img_food, "china.png");

    play_bkmusic();
    for (; is_run(); delay_fps(60)) {
        // 处理鼠标消息
        mouse_msg msg = { 0 };
        while (mousemsg()) {
            msg = getmouse();
            int mouseX = msg.x;
            int mouseY = msg.y;

            // 更新按钮悬停状态
            startButton.hover = isMouseOverButton(mouseX, mouseY, startButton);
            difficultyButton.hover = isMouseOverButton(mouseX, mouseY, difficultyButton);
            rulesButton.hover = isMouseOverButton(mouseX, mouseY, rulesButton);
            recordsButton.hover = isMouseOverButton(mouseX, mouseY, recordsButton);
            exitButton.hover = isMouseOverButton(mouseX, mouseY, exitButton);
            backButton.hover = isMouseOverButton(mouseX, mouseY, backButton);
            simpleButton.hover = isMouseOverButton(mouseX, mouseY, simpleButton);
            commonButton.hover = isMouseOverButton(mouseX, mouseY, commonButton);
            difficultButton.hover = isMouseOverButton(mouseX, mouseY, difficultButton);

            if (msg.is_left() && msg.is_down()) {
                switch (gameState) {
                case START_MENU:
                    if (isMouseOverButton(mouseX, mouseY, startButton)) {
                        gameState = IN_GAME;
                        initGame();
                    }
                    else if (isMouseOverButton(mouseX, mouseY, difficultyButton)) {
                        gameState = DIFFICULTY_SELECT;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, rulesButton)) {
                        gameState = RULES_SCREEN;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, recordsButton)) {
                        gameState = RECORDS_CHECK;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, exitButton)) {
                        closegraph();
                        return 0;
                    }
                    break;

                case DIFFICULTY_SELECT:
                    if (isMouseOverButton(mouseX, mouseY, simpleButton)) {
                        index = SIMPLE;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, commonButton)) {
                        index = COMMON;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, difficultButton)) {
                        index = DIFFICULT;
                    }
                    else if (isMouseOverButton(mouseX, mouseY, backButton)) {
                        gameState = START_MENU;
                    }
                    break;

                case RULES_SCREEN:
                    if (isMouseOverButton(mouseX, mouseY, backButton)) {
                        gameState = START_MENU;
                    }
                    break;
                case RECORDS_CHECK:
                    if (isMouseOverButton(mouseX, mouseY, backButton)) {
                        gameState = START_MENU;
                    }
                    break;
                }
            }
        }

        switch (gameState) {
        case START_MENU:
            handleStartMenu();
            break;
        case DIFFICULTY_SELECT:
            handleDifficultySelect();
            break;
        case RULES_SCREEN:
            handleRulesScreen();
            break;
        case RECORDS_CHECK:
            handleRecordsCheck();
            break;
        case IN_GAME:
            runGame();
            DrawPicture();
            delay_ms(getCurrentDelay());
            break;
        case GAME_OVER:
            DrawGameOver();
            break;
        }
    }
    delimage(img_menu);
    delimage(img_barrier);
    delimage(img_headup);
    delimage(img_headdown);
    delimage(img_headleft);
    delimage(img_headright);
    delimage(img_tail);
    delimage(img_food);
    closegraph();
    return 0;
}