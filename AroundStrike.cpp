#include "AroundStrike.h"
#include "Constants.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"
#include <iostream>
#include <vector>

AroundStrike::AroundStrike(int radius, int damage, int energyCost)
    : radius{radius}, damage{damage}, energyCost{energyCost}
{
}

bool AroundStrike::use(Robot &robot, Field &field, int, int)
{
    if (robot.getEnergy() < energyCost) {
        return false;
    }
    robot.changeEnergy(robot.getEnergy() - energyCost);
    std::vector<Robot *> robots = field.getRobotsInRadius(robot.getX(), robot.getY(), radius);
    for (size_t i = 0; i < robots.size(); i++) {
        if (robots[i]->isAlive() && robots[i]->getTeam() != robot.getTeam()) {
            robots[i]->takeDamage(damage);
            robots[i]->addStatus(std::make_unique<Overload>());
            if (!robots[i]->isAlive()) {
                robot.changeExperience(robot.getExperience() + kCollisionExperienceReward);
            }
        }
    }
    return true;
}

int AroundStrike::getId() const
{
    return kAroundStrikeId;
}

std::string AroundStrike::getName() const
{
    return "Удар вокруг";
}

void AroundStrike::update()
{
    radius += 1;
}

std::vector<int> AroundStrike::getParameters() const
{
    return {radius, damage, energyCost};
}