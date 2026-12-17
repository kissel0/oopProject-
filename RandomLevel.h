#pragma once
#include "Robot.h"
#include <deque>

class Field;
class Factory;
class RandomLevel {
private:
    int obstacleCount;
    void generateObstacles(Field &field);
    void generateStatuses(Field &field, int level);

public:
    RandomLevel();
    void generate(Field &field, Robot &player, Factory &factory, std::deque<Robot> &enemy, int level);
};