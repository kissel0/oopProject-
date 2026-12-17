#pragma once
#include "Status.h"
#include <string>

class Robot;

class Shield : public Status {
private:
    int absorbDamage;

public:
    Shield(int absorbDamage);
    int getId() const override;
    int getValue() const override;
    std::string getName() const override;
    void merge(const Status &other) override;
    void update(Robot &robot) override;
    bool isExpired() const override;
    void reduceValue(int damage) override;
};