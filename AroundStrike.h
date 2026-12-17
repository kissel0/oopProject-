#pragma once
#include "Ability.h"


class AroundStrike : public Ability {
private:
    int radius;
    int damage;
    int energyCost;

public:
    AroundStrike(int radius, int damage, int energyCost);
    bool use(Robot &robot, Field &field, int x, int y) override;
    int getId() const override;
    std::string getName() const override;
    void update() override;
    std::vector<int> getParameters() const override;
};