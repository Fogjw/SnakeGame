#include "Snake.h"
void Snake::move_up() {
    LastTail.x = Nodes[length - 1].x;
    LastTail.y = Nodes[length - 1].y;
    for (int i = length - 1; i > 0; --i) {
        Nodes[i].x = Nodes[i - 1].x;
        Nodes[i].y = Nodes[i - 1].y;
    }
    Nodes[0].y -= GRID_SIZE;
}

void Snake::move_down() {
    LastTail.x = Nodes[length - 1].x;
    LastTail.y = Nodes[length - 1].y;
    for (int i = length - 1; i > 0; --i) {
        Nodes[i].x = Nodes[i - 1].x;
        Nodes[i].y = Nodes[i - 1].y;
    }
    Nodes[0].y += GRID_SIZE;
}

void Snake::move_left() {
    LastTail.x = Nodes[length - 1].x;
    LastTail.y = Nodes[length - 1].y;
    for (int i = length - 1; i > 0; --i) {
        Nodes[i].x = Nodes[i - 1].x; Nodes[i].y = Nodes[i - 1].y;
    }
    Nodes[0].x -= GRID_SIZE;
}

void Snake::move_right() {
    LastTail.x = Nodes[length - 1].x;
    LastTail.y = Nodes[length - 1].y;
    for (int i = length - 1; i > 0; --i) {
        Nodes[i].x = Nodes[i - 1].x;
        Nodes[i].y = Nodes[i - 1].y;
    }
    Nodes[0].x += GRID_SIZE;
}

void Snake::beLonger() {
    length++;
    Nodes[length - 1].x = LastTail.x;
    Nodes[length - 1].y = LastTail.y;
}

bool Snake::isCrashToWall() {
    return (Nodes[0].x >= WIDTH || Nodes[0].x < 0 || Nodes[0].y >= HEIGHT || Nodes[0].y < 0);
}

bool Snake::isCrashToItself() {
    for (int i = 1; i < length; i++) {
        if (Nodes[i].x == Nodes[0].x && Nodes[i].y == Nodes[0].y) return true;
    }
    return false;
}