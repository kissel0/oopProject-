#include "Shield.h"
#include "Constants.h"


Shield::Shield(int absorbDamage) : absorbDamage{absorbDamage} {}

int Shield::getId() const
{
    return kShieldId;
}

int Shield::getValue() const
{
    return absorbDamage;
}

void Shield::merge(const Status &other)
{
    absorbDamage += other.getValue();
}

void Shield::update(Robot &)
{
    return;
}

std::string Shield::getName() const
{
    return "Щит";
}

bool Shield::isExpired() const
{
    if (absorbDamage <= 0)
        return true;
    return false;
}

void Shield::reduceValue(int damage)
{
    absorbDamage -= damage;
}