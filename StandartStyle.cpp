#include "StandartStyle.h"

CellStyle StandardStyle::getStyle(int mode, Entity entity) const
{
    if (mode == 2 && entity == Entity::Enemy)
        return {'E', "31"};
    if (mode == 3 && entity == Entity::Obstacle)
        return {' ', "48;5;245"};
    if (mode == 4 && entity == Entity::SingleStatus)
        return {'-', "38;5;210"};
    if (mode == 4 && entity == Entity::DoubleStatus)
        return {'-', "38;5;216"};
    switch (entity) {
        case Entity::Player:
            return {'R', "0"};
        case Entity::Enemy:
            return {'E', "0"};
        case Entity::Obstacle:
            return {'*', "0"};
        case Entity::FactoryCell:
            return {'F', "0"};
        default:
            return {'-', "0"};
    }
}

const std::string &StandardStyle::getError() const
{
    return error;
}