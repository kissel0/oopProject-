#pragma once
#include "Ability.h"


class Teleportation : public Ability {
private:
    int range;
    int energyCost;

public:
    Teleportation(int range, int energyCost);
    bool use(Robot &robot, Field &field, int x, int y) override;
    int getId() const override;
    std::string getName() const override;
    void update() override;
    std::vector<int> getParameters() const override;
};
