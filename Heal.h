#pragma once
#include "Ability.h"


class Heal : public Ability {
private:
    int healAmount;
    int energyCost;

public:
    Heal(int healAmount, int energyCost);
    bool use(Robot &robot, Field &field, int x, int y) override;
    int getId() const override;
    std::string getName() const override;
    void update() override;
    std::vector<int> getParameters() const override;
};