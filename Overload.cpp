#include "Overload.h"
#include "Constants.h"


Overload::Overload() {}

int Overload::getId() const
{
    return kOverloadId;
}

int Overload::getValue() const
{
    return 1;
}

void Overload::merge(const Status &)
{
    return;
}

void Overload::update(Robot &)
{
    return;
}

std::string Overload::getName() const
{
    return "Перегрузка";
}

bool Overload::isExpired() const
{
    return false;
}