#pragma once
#include <string>
#include <vector>

class Robot;

class Status {
public:
    virtual ~Status() = default;
    virtual int getId() const = 0;
    virtual std::string getName() const = 0;
    virtual void merge(const Status &other) = 0;
    virtual int getValue() const = 0;
    virtual void update(Robot &robot) = 0;
    virtual bool isExpired() const = 0;
    virtual void reduceValue(int) {};
    virtual std::vector<int> getParameters() const
    {
        return {getValue()};
    };
};