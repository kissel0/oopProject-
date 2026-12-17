#pragma once
#include "Cell.h"
#include <vector>

class Robot;
class Factory;
class Field {
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;
    int checkSize(int size);
    void relocateRobot(Robot &robot, int newX, int newY);

public:
    Field(int width, int height);
    bool moveRobot(Robot &robot, int newX, int newY);
    bool firstMove(Robot &robot, int newX, int newY);
    int getWidth() const;
    int getHeight() const;
    const Cell &getCell(int x, int y) const;
    void setObstacle(int x, int y);
    void placeFactory(Factory &factory);
    bool PlaceFactoryEnemy(Robot &robot, Factory &factory);
    std::vector<Robot *> getRobotsInRadius(int x, int y, int radius) const;
    void removeDeadRobots();
    Robot *getRobotAt(int x, int y) const;
    bool teleportRobot(Robot &robot, int newX, int newY);
    void addStatusToCell(int x, int y, std::unique_ptr<Status> status);
};