#include "Slow.h"
#include "Constants.h"


Slow::Slow(int countSlow) : countSlow{countSlow} {}

int Slow::getId() const
{
    return kSlowId;
}

int Slow::getValue() const
{
    return countSlow;
}

void Slow::merge(const Status &other)
{
    countSlow += other.getValue();
}

void Slow::update(Robot &)
{
    countSlow--;
}

std::string Slow::getName() const
{
    return "Замедление";
}

bool Slow::isExpired() const
{
    if (countSlow <= 0)
        return true;
    return false;
}
