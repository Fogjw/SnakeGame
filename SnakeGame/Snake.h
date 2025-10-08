#ifndef SNAKE_H
#define SNAKE_H

#include "Enum.h"
#include "Macro.h"
using namespace std;

typedef struct snakeNode { int x; int y; } snakeNode;


class Snake {
public:
    snakeNode LastTail;     //尾部节点用于增长长度
    Snake() : length(3), cur_onto(RIGHT) { reset(); }
    void reset() {
        length = 3;
        cur_onto = RIGHT;
        Nodes[0].x = (GRID_WIDTH / 2) * GRID_SIZE;
        Nodes[0].y = (GRID_HEIGHT / 2) * GRID_SIZE;
        Nodes[1].x = Nodes[0].x - GRID_SIZE; Nodes[1].y = Nodes[0].y;
        Nodes[2].x = Nodes[1].x - GRID_SIZE; Nodes[2].y = Nodes[1].y;
        LastTail.x = Nodes[2].x; LastTail.y = Nodes[2].y;
    }
    int getLength() { return length; }
    onto getOnto() { return cur_onto; }
    void changeOnto(onto i) { cur_onto = i; }
    snakeNode getHeadNode() { return Nodes[0]; }
    snakeNode* getsnake() { return Nodes; }
    void move_up();
    void move_down();
    void move_left();
    void move_right();
    void beLonger();
    bool isCrashToWall();
    bool isCrashToItself();
private:
    int length;
    snakeNode Nodes[GRID_WIDTH * GRID_HEIGHT];
    onto cur_onto;
};

#endif#pragma once
