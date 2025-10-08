#ifndef FUNCTION_H
#define FUNCTIO_H

#include <string>
#include "Common.h"
using namespace std;

string coordToStr(int x, int y);
bool isGenerateReasonable();
bool isEatFood();
bool isCrashToBarrier();
void initGame();
bool isGameOver();
Barrier generateBarrier(difficulty index);
Food generateFood();
void generate();
void move();
int getCurrentDelay();

#endif#pragma once
