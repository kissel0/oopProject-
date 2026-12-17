#include "Field.h"
#include "Constants.h"
#include "Factory.h"
#include "Robot.h"
#include <cstdlib>
#include <memory>
#include <utility>

Field::Field(int width, int height) : width{checkSize(width)}, height{checkSize(height)}
{
    cells.reserve(this->width);
    for (int i = 0; i < this->width; i++) {
        cells.emplace_back();
        cells.back().reserve(this->height);

        for (int j = 0; j < this->height; j++) {
            cells.back().emplace_back(true);
        }
    }
}

int Field::checkSize(int size)
{
    if (size < kMinFieldSize)
        return kMinFieldSize;
    if (size > kMaxFieldSize)
        return kMaxFieldSize;
    return size;
}

bool Field::moveRobot(Robot &robot, int newX, int newY)
{
    if (!robot.canMove())
        return false;
    if ((newX >= 0 && newX <= width - 1) && (newY >= 0 && newY <= height - 1)) {
        if (robot.getEnergy() < kMovementEnergyCost)
            return false;
        if (cells[newX][newY].getIsPossible() && cells[newX][newY].isFree()) {
            relocateRobot(robot, newX, newY);
            robot.changeEnergy(robot.getEnergy() - kMovementEnergyCost);
            return true;
        }
        if (!cells[newX][newY].isFree()) {
            Robot *otherRob = cells[newX][newY].getRobot();
            if (otherRob == nullptr)
                return false;
            robot.collision(*otherRob);
            if (!otherRob->isAlive()) {
                cells[newX][newY].removeRobot();
                relocateRobot(robot, newX, newY);
                robot.changeEnergy(robot.getEnergy() - kMovementEnergyCost);
            }
            if (!robot.isAlive())
                cells[robot.getX()][robot.getY()].removeRobot();
            return true;
        }
    }
    return false;
}

bool Field::firstMove(Robot &robot, int newX, int newY)
{
    if (newX < 0 || newX >= width || newY < 0 || newY >= height)
        return false;
    if (cells[newX][newY].getIsPossible() && cells[newX][newY].isFree()) {
        cells[newX][newY].setRobot(&robot);
        robot.changePosition(newX, newY);
        return true;
    }
    return false;
}

int Field::getWidth() const
{
    return width;
}

int Field::getHeight() const
{
    return height;
}

const Cell &Field::getCell(int x, int y) const
{
    return cells[x][y];
}

void Field::setObstacle(int x, int y)
{
    cells[x][y].changePassability(false);
}

void Field::placeFactory(Factory &factory)
{
    for (int i = 0; i < kFactorySize; i++) {
        for (int j = 0; j < kFactorySize; j++) {
            cells[factory.getX() + i][factory.getY() + j].changePassability(true);
            cells[factory.getX() + i][factory.getY() + j].setFactory(&factory);
        }
    }
}

bool Field::PlaceFactoryEnemy(Robot &robot, Factory &factory)
{
    for (int x = factory.getX() - 1; x <= factory.getX() + kFactorySize; x++) {
        for (int y = factory.getY() - 1; y <= factory.getY() + kFactorySize; y++) {
            if (x >= 0 && x < width && y >= 0 && y < height) {
                if (cells[x][y].getIsPossible() && cells[x][y].isFree()) {
                    cells[x][y].setRobot(&robot);
                    robot.changePosition(x, y);
                    return true;
                }
            }
        }
    }
    return false;
}

std::vector<Robot *> Field::getRobotsInRadius(int x, int y, int radius) const
{
    std::vector<Robot *> robots;
    for (int i = x - radius; i <= x + radius; i++) {
        if (i >= 0 && i < width) {
            for (int j = y - radius; j <= y + radius; j++) {
                if (j >= 0 && j < height) {
                    if ((i != x || j != y) && cells[i][j].getRobot() != nullptr) {
                        robots.push_back(cells[i][j].getRobot());
                    }
                }
            }
        }
    }
    return robots;
}

void Field::removeDeadRobots()
{
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            Robot *robot = cells[i][j].getRobot();
            if (robot != nullptr && !robot->isAlive()) {
                cells[i][j].removeRobot();
            }
        }
    }
}

Robot *Field::getRobotAt(int x, int y) const
{
    if (x >= 0 && x < width && y >= 0 && y < height)
        return cells[x][y].getRobot();
    return nullptr;
}

void Field::relocateRobot(Robot &robot, int newX, int newY)
{
    cells[robot.getX()][robot.getY()].removeRobot();
    cells[newX][newY].setRobot(&robot);
    robot.changePosition(newX, newY);
    std::unique_ptr<Status> status = cells[newX][newY].takeRandomStatus();
    if (status != nullptr)
        robot.addStatus(std::move(status));
}

bool Field::teleportRobot(Robot &robot, int newX, int newY)
{
    if (newX < 0 || newX >= width || newY < 0 || newY >= height)
        return false;
    if (!cells[newX][newY].getIsPossible() || !cells[newX][newY].isFree())
        return false;
    relocateRobot(robot, newX, newY);
    return true;
}

void Field::addStatusToCell(int x, int y, std::unique_ptr<Status> status)
{
    cells[x][y].addStatus(std::move(status));
}