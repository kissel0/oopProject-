#pragma once
#include <string>
#include <vector>


class Robot;
class Field;
class Ability {
public:
    virtual bool use(Robot &robot, Field &field, int x, int y) = 0;
    virtual ~Ability() = default;
    virtual int getId() const = 0;
    virtual std::string getName() const = 0;
    virtual void update() = 0;
    virtual std::vector<int> getParameters() const = 0;
};