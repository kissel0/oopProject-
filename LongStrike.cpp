#include "LongStrike.h"
#include "Burning.h"
#include "Constants.h"
#include "Field.h"
#include "Robot.h"
#include <memory>
#include <vector>

LongStrike::LongStrike(int radius, int damage, int energyCost)
    : radius{radius}, damage{damage}, energyCost{energyCost}
{
}

bool LongStrike::use(Robot &robot, Field &field, int x, int y)
{
    if (robot.getEnergy() < energyCost) {
        return false;
    }
    std::vector<Robot *> robots = field.getRobotsInRadius(robot.getX(), robot.getY(), radius);
    Robot *target = field.getRobotAt(x, y);
    if (target == nullptr || !target->isAlive() || target->getTeam() == robot.getTeam()) {
        return false;
    }
    bool targetInRange = false;
    for (size_t i = 0; i < robots.size(); i++) {
        if (robots[i] == target) {
            targetInRange = true;
        }
    }
    if (!targetInRange)
        return false;
    robot.changeEnergy(robot.getEnergy() - energyCost);
    target->takeDamage(damage);
    if (!target->isAlive()) {
        robot.changeExperience(robot.getExperience() + kCollisionExperienceReward);
    } else {
        target->addStatus(std::make_unique<Burning>(kBurningDuration, kBurningDamage));
    }
    return true;
}

int LongStrike::getId() const
{
    return kLongStrikeId;
}

std::string LongStrike::getName() const
{
    return "Дальний удар";
}

void LongStrike::update()
{
    damage += 10;
}

std::vector<int> LongStrike::getParameters() const
{
    return {radius, damage, energyCost};
}