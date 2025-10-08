#ifndef OBJECT_H
#define OBJECT_H

#include "Enum.h"
#include "Macro.h"
#include <cstdlib>
#include <ctime>
using namespace std;

typedef struct barrier { int x; int y; } barrier;

int getRandomNum(int min, int max);

class Food {
public:
    int x;
    int y;
    bool isExist;
    Food() { reset(); }
    void reset() {
        x = getRandomNum(0, GRID_WIDTH) * GRID_SIZE;
        y = getRandomNum(0, GRID_HEIGHT) * GRID_SIZE;
        isExist = false;
    }
};

class Barrier {
public:
    barrier difficult[10];
    barrier common[5];
    barrier simple;
    Barrier() = default;
    Barrier(difficulty index) { reset(index); }
    void reset(difficulty index) {
        if (index == COMMON) {
            for (int i = 0; i < 5; i++) {
                common[i].x = getRandomNum(0, GRID_WIDTH) * GRID_SIZE;
                common[i].y = getRandomNum(0, GRID_HEIGHT) * GRID_SIZE;
            }
        }
        else if (index == DIFFICULT) {
            for (int i = 0; i < 10; i++) {
                difficult[i].x = getRandomNum(0, GRID_WIDTH) * GRID_SIZE;
                difficult[i].y = getRandomNum(0, GRID_HEIGHT) * GRID_SIZE;
            }
        }
        else {
            simple.x = getRandomNum(0, GRID_WIDTH) * GRID_SIZE;
            simple.y = getRandomNum(0, GRID_HEIGHT) * GRID_SIZE;
        }
    }
};
#endif#pragma once
