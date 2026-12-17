#pragma once
#include "Robot.h"
#include <deque>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

class Field;
class Factory;

class FixedLevel {
private:
    struct StatusData {
        int x, y;
        int statusId;
    };
    struct EnemyData {
        int x, y;
        int rank;
        int abilityId;
    };
    int width, height;
    int playerX, playerY;
    int factoryX, factoryY;
    std::vector<std::pair<int, int>> obstacles;
    std::vector<StatusData> statuses;
    std::vector<EnemyData> enemies;
    bool checkPosition(int x, int y);
    void readLevel(int level);
    void readSection(std::ifstream &file, const std::string &expectedSection);
    void readSize(std::ifstream &file);
    void readPlayer(std::ifstream &file);
    void readObstacles(std::ifstream &file);
    void readStatuses(std::ifstream &file);
    void readFactory(std::ifstream &file);
    void readEnemies(std::ifstream &file);

public:
    void generate(Field &field, Robot &player, Factory &factory, std::deque<Robot> &enemy, int level);
};