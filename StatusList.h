#pragma once
#include "Status.h"
#include <memory>
#include <vector>

class Robot;

class StatusList {
private:
    std::vector<std::unique_ptr<Status>> statuses;

public:
    void add(std::unique_ptr<Status> status);
    bool has(int id) const;
    void remove(int id);
    void updateAll(Robot &owner);
    int absorbDamage(int damage);
    void clear();
    int getStatusCount() const;
    const Status *getStatusAt(int index) const;
};