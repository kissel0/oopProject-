#include "Burning.h"
#include "Constants.h"
#include "Robot.h"


Burning::Burning(int duration, int damage) : duration{duration}, damage{damage} {}

int Burning::getId() const
{
    return kBurningId;
}

int Burning::getValue() const
{
    return duration;
}

void Burning::merge(const Status &other)
{
    duration += other.getValue();
}

void Burning::update(Robot &robot)
{
    duration--;
    robot.takeDamage(damage);
}

std::string Burning::getName() const
{
    return "Горение";
}

bool Burning::isExpired() const
{
    if (duration <= 0)
        return true;
    return false;
}

std::vector<int> Burning::getParameters() const
{
    return {duration, damage};
}