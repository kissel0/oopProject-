#pragma once
#include "Status.h"
#include <memory>
#include <vector>

class Factory;
class Robot;
class Cell {
private:
    bool isPossible;
    Factory *factory;
    Robot *robot;
    std::vector<std::unique_ptr<Status>> statuses;

public:
    Cell(bool isPossible);
    bool getIsPossible() const;
    bool isFree() const;
    void setRobot(Robot *robot);
    void setFactory(Factory *factory);
    void removeRobot();
    void changePassability(bool newPos);
    Robot *getRobot() const;
    Factory *getFactory() const;
    bool addStatus(std::unique_ptr<Status> status);
    std::unique_ptr<Status> takeRandomStatus();
    int getStatusCount() const;
    bool hasStatus(int id) const;
    const Status *getStatusAt(int index) const;
};