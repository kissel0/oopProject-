#pragma once
#include "Status.h"
#include <string>

class Robot;

class Slow : public Status {
private:
    int countSlow;

public:
    Slow(int countSlow);
    int getId() const override;
    int getValue() const override;
    std::string getName() const override;
    void merge(const Status &other) override;
    void update(Robot &robot) override;
    bool isExpired() const override;
};