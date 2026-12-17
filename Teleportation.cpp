#include "Teleportation.h"
#include "Constants.h"
#include "Field.h"
#include "Robot.h"
#include <cstdlib>


Teleportation::Teleportation(int range, int energyCost) : range{range}, energyCost{energyCost} {}

bool Teleportation::use(Robot &robot, Field &field, int x, int y)
{
    if (robot.getEnergy() < energyCost + kMovementEnergyCost) {
        return false;
    }
    if (x < robot.getX() - range || x > robot.getX() + range || y < robot.getY() - range ||
        y > robot.getY() + range) {
        return false;
    }
    if (!field.teleportRobot(robot, x, y)) {
        return false;
    }
    robot.changeEnergy(robot.getEnergy() - energyCost);
    return true;
}

int Teleportation::getId() const
{
    return kTeleportationId;
}

std::string Teleportation::getName() const
{
    return "Телепортация";
}

void Teleportation::update()
{
    if (energyCost >= 10)
        energyCost -= 10;
    else
        energyCost = 0;
}

std::vector<int> Teleportation::getParameters() const
{
    return {range, energyCost};
}