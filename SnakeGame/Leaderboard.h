#ifndef LEADERBOARD_H
#define LEADERBOARD_H
#include <cstdio> 
using namespace std;
class leaderboard {
public:
    int score_simple;
    int score_common;
    int score_difficult;

    leaderboard() {
        loadFromFile(); // 从文件加载记录
    }

    ~leaderboard() {
        saveToFile(); // 程序退出时保存记录
    }

    void saveToFile() {
        FILE* file = fopen("snake_records.dat", "wb");
        if (file) {
            fwrite(&score_simple, sizeof(int), 1, file);
            fwrite(&score_common, sizeof(int), 1, file);
            fwrite(&score_difficult, sizeof(int), 1, file);
            fclose(file);
        }
    }

    void loadFromFile() {
        FILE* file = fopen("snake_records.dat", "rb");
        if (file) {
            fread(&score_simple, sizeof(int), 1, file);
            fread(&score_common, sizeof(int), 1, file);
            fread(&score_difficult, sizeof(int), 1, file);
            fclose(file);
        }
        else {
            score_simple = 0;
            score_common = 0;
            score_difficult = 0;
        }
    }
};
#endif#pragma once
