#include "Constants.h"
#include "Field.h"
#include "Robot.h"
#include <iostream>

template <typename Style> Visual<Style>::Visual() : visualMode{1}, style{} {}

template <typename Style> Entity Visual<Style>::getEntity(const Cell &cell) const
{
    if (!cell.getIsPossible())
        return Entity::Obstacle;
    if (cell.getFactory() != nullptr)
        return Entity::FactoryCell;
    if (cell.getRobot() != nullptr) {
        if (cell.getRobot()->getTeam() == kPlayerTeamId)
            return Entity::Player;
        return Entity::Enemy;
    }
    if (cell.getStatusCount() == 1)
        return Entity::SingleStatus;
    if (cell.getStatusCount() == 2)
        return Entity::DoubleStatus;
    return Entity::Empty;
}

template <typename Style> void Visual<Style>::drawCell(const Cell &cell) const
{
    Entity entity = getEntity(cell);
    CellStyle cellStyle = style.getStyle(visualMode, entity);
    std::cout << "\033[" << cellStyle.color << "m" << cellStyle.symbol << "\033[0m";
}

template <typename Style> void Visual<Style>::drawInfo(const Robot &robot)
{
    std::cout << "Характеристики игрока:\n";
    std::cout << "Здоровье: " << robot.getHealth() << "/" << robot.getMaxHealth() << "\n";
    std::cout << "Энергия: " << robot.getEnergy() << "/" << robot.getMaxEnergy() << "\n";
    std::cout << "Опыт: " << robot.getExperience() << "/" << robot.getNextRank() << "\n";
    std::cout << "Атака: " << robot.getAttack() << "\n";
    if (robot.hasStatus(kSlowId))
        std::cout << "Статус: Замедление\n";
    if (robot.hasStatus(kOverloadId))
        std::cout << "Статус: Перегрузка\n";
    if (robot.hasStatus(kBurningId))
        std::cout << "Статус: Горение\n";
    if (robot.hasStatus(kShieldId))
        std::cout << "Статус: Щит\n";
}

template <typename Style> void Visual<Style>::setVisualMode(int mode)
{
    visualMode = mode;
}

template <typename Style> void Visual<Style>::showStyleError() const
{
    if (!style.getError().empty()) {
        std::cout << style.getError() << "\n";
    }
}

template <typename Style> void Visual<Style>::draw(const Field &field)
{
    std::cout << " ";
    for (int k = 0; k < field.getWidth(); k++) {
        std::cout << " " << k;
    }
    std::cout << "\n";
    for (int j = 0; j < field.getHeight(); j++) {
        if (j < 10)
            std::cout << j << " |";
        else
            std::cout << j << "|";
        for (int i = 0; i < field.getWidth(); i++) {
            drawCell(field.getCell(i, j));
            std::cout << "|";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}