#include "Heal.h"
#include "Constants.h"
#include "Robot.h"
#include "Shield.h"
#include <iostream>

Heal::Heal(int healAmount, int energyCost) : healAmount{healAmount}, energyCost{energyCost} {}

bool Heal::use(Robot &robot, Field &, int, int)
{
    if (robot.getEnergy() < energyCost) {
        return false;
    }
    int moreHealth = robot.getHealth() + healAmount - robot.getMaxHealth();
    robot.changeEnergy(robot.getEnergy() - energyCost);
    robot.changeHealth(robot.getHealth() + healAmount);
    if (moreHealth > 0)
        robot.addStatus(std::make_unique<Shield>(moreHealth));
    return true;
}

int Heal::getId() const
{
    return kHealId;
}

std::string Heal::getName() const
{
    return "Лечение";
}

void Heal::update()
{
    healAmount += 10;
}

std::vector<int> Heal::getParameters() const
{
    return {healAmount, energyCost};
}