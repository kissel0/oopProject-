#include "Factory.h"
#include "Constants.h"
#include "Heal.h"
#include "Teleportation.h"
#include <cstdlib>
#include <memory>

Factory::Factory(int interval, int x, int y) : interval{interval}, x{x}, y{y} {}

bool Factory::isInterval(int currentMove)
{
    if (currentMove % interval == 0)
        return true;
    return false;
}

Robot Factory::createEnemy(int level)
{
    int abilityId;
    if (rand() % 2 == 0) {
        abilityId = kHealId;
    } else {
        abilityId = kTeleportationId;
    }
    return createEnemy(level, abilityId);
}

Robot Factory::createEnemy(int rank, int abilityId)
{
    Robot enemy{kEnemyInitialHealth, kEnemyMaxHealth,         kEnemyInitialAttack,   kEnemyInitialEnergy,
                kEnemyMaxEnergy,     kEnemyInitialExperience, kEnemyInitialNextRank, kEnemyTeamId};
    if (abilityId == kHealId) {
        enemy.addAbility(std::make_unique<Heal>(kHealthUP, kHealEnergyCost));
    } else {
        enemy.addAbility(std::make_unique<Teleportation>(kTeleportRange, kTeleportEnergyCost));
    }
    for (int i = 0; i < rank - 1; i++) {
        enemy.increaseRank();
    }
    enemy.changeHealth(enemy.getMaxHealth());
    enemy.changeEnergy(enemy.getMaxEnergy());
    return enemy;
}

int Factory::getX() const
{
    return x;
}

int Factory::getY() const
{
    return y;
}

int Factory::getInterval() const
{
    return interval;
}