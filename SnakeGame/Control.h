#ifndef CONTROL_H
#define CONTROL_H

#include "Common.h"

using namespace std;

void runGame();
void keyControl();
void DrawPicture();
void DrawGameOver();
void play_bkmusic();

void drawButton(Button btn);
bool isMouseOverButton(int x, int y, Button btn);

void handleStartMenu();
void handleDifficultySelect();
void handleRulesScreen();
void handleRecordsCheck();

#endif#pragma once
