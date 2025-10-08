#ifndef COMMON_H
#define COMMON_H

#include <graphics.h>
#include "Snake.h"
#include "Object.h"
#include "Enum.h"
#include "Leaderboard.h"
#include "Botton.h"

extern Snake snake;
extern difficulty index;
extern Food food;
extern Barrier barriers;
extern leaderboard lb;
extern GameState gameState;

extern Button startButton;
extern Button difficultyButton;
extern Button rulesButton;
extern Button recordsButton;
extern Button exitButton;
extern Button backButton;
extern Button simpleButton;
extern Button commonButton;
extern Button difficultButton;

extern int baseDelay;
extern int minDelay;
extern int speedIncreaseInterval;
extern int foodEaten;

extern PIMAGE img_menu;
extern PIMAGE img_headup;
extern PIMAGE img_headdown;
extern PIMAGE img_headleft;
extern PIMAGE img_headright;
extern PIMAGE img_tail;
extern PIMAGE img_barrier;
extern PIMAGE img_food;

#endif#pragma once
