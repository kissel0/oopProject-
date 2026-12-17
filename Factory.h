#pragma once

#include "Robot.h"

class Factory {
private:
    int size = 2;
    int interval;
    int x;
    int y;

public:
    Factory(int interval, int x, int y);
    bool isInterval(int currentMove);
    Robot createEnemy(int level);
    Robot createEnemy(int rank, int abilityId);
    int getX() const;
    int getY() const;
    int getInterval() const;
};