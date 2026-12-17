#include "StatusList.h"
#include "Constants.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

void StatusList::add(std::unique_ptr<Status> status)
{
    for (size_t i = 0; i < statuses.size(); i++) {
        if (statuses[i]->getId() == status->getId()) {
            statuses[i]->merge(*status);
            return;
        }
    }
    statuses.push_back(std::move(status));
}

bool StatusList::has(int id) const
{
    for (std::size_t i = 0; i < statuses.size(); i++) {
        if (id == statuses[i]->getId())
            return true;
    }
    return false;
}

void StatusList::remove(int id)
{
    for (std::size_t i = 0; i < statuses.size(); i++) {
        if (id == statuses[i]->getId()) {
            statuses.erase(statuses.begin() + i);
            break;
        }
    }
}

void StatusList::updateAll(Robot &owner)
{
    for (std::size_t i = 0; i < statuses.size(); i++) {
        statuses[i]->update(owner);
    }
    std::size_t j = 0;
    while (j < statuses.size()) {
        if (statuses[j]->isExpired()) {
            remove(statuses[j]->getId());
        } else {
            j++;
        }
    }
}

int StatusList::absorbDamage(int damage)
{
    for (size_t i = 0; i < statuses.size(); i++) {
        if (statuses[i]->getId() == kShieldId) {
            int minDam = std::min(damage, statuses[i]->getValue());
            statuses[i]->reduceValue(minDam);
            damage -= minDam;
            break;
        }
    }
    return damage;
}

void StatusList::clear()
{
    statuses.clear();
}

int StatusList::getStatusCount() const
{
    return statuses.size();
}

const Status *StatusList::getStatusAt(int index) const
{
    if (index < 0 || index >= getStatusCount())
        return nullptr;
    return statuses[index].get();
}
