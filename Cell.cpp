#include "Cell.h"
#include <cstdlib>
#include <iostream>
#include <utility>


Cell::Cell(bool isPossible) : isPossible{isPossible}, factory{nullptr}, robot{nullptr} {}

bool Cell::getIsPossible() const
{
    return isPossible;
}

bool Cell::isFree() const
{
    if (robot == nullptr && factory == nullptr)
        return true;
    return false;
}

void Cell::setRobot(Robot *robot)
{
    if (getIsPossible() && isFree())
        this->robot = robot;
}

void Cell::setFactory(Factory *factory)
{
    if (getIsPossible() && isFree())
        this->factory = factory;
}


void Cell::removeRobot()
{
    this->robot = nullptr;
}

void Cell::changePassability(bool newPos)
{
    isPossible = newPos;
}

Robot *Cell::getRobot() const
{
    return robot;
}

Factory *Cell::getFactory() const
{
    return factory;
}

bool Cell::addStatus(std::unique_ptr<Status> status)
{
    if (statuses.size() >= 2 || status == nullptr)
        return false;

    statuses.push_back(std::move(status));
    return true;
}

std::unique_ptr<Status> Cell::takeRandomStatus()
{
    if (statuses.empty())
        return nullptr;

    int index = rand() % statuses.size();

    std::unique_ptr<Status> status = std::move(statuses[index]);
    statuses.erase(statuses.begin() + index);

    return status;
}

int Cell::getStatusCount() const
{
    return statuses.size();
}

bool Cell::hasStatus(int id) const
{
    for (const auto &status : statuses) {
        if (status->getId() == id) {
            return true;
        }
    }
    return false;
}

const Status *Cell::getStatusAt(int index) const
{
    if (index < 0 || index >= getStatusCount())
        return nullptr;
    return statuses[index].get();
}