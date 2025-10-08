#include "Object.h"

//辅助函数，生成范围[min,max)随机数
int getRandomNum(int min, int max) {
    return rand() % (max - min) + min;
}
