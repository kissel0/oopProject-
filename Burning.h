#pragma once
#include "Status.h"
#include <string>

class Robot;

class Burning : public Status {
private:
    int duration;
    int damage;

public:
    Burning(int duration, int damage);
    int getId() const override;
    int getValue() const override;
    std::string getName() const override;
    void merge(const Status &other) override;
    void update(Robot &robot) override;
    bool isExpired() const override;
    std::vector<int> getParameters() const override;
};