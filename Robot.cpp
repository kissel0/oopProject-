#include "Robot.h"
#include "Constants.h"
#include "Status.h"
#include "StatusList.h"
#include <cstddef>
#include <utility>


Robot::Robot(int health, int maxHealth, int attack, int energy, int maxEnergy, int experience, int nextRank,
             int team, int countRankUp)
    : maxHealth{checkZero(maxHealth)}, maxEnergy{checkZero(maxEnergy)}, team{team}, x{0}, y{0},
      countRankUp{checkZero(countRankUp)}
{
    changeNextrank(nextRank);
    changeHealth(health);
    changeAttack(attack);
    changeEnergy(energy);
    changeExperience(experience);
}

int Robot::checkZero(int characteristic)
{
    if (characteristic < 0)
        characteristic = 0;
    return characteristic;
}

void Robot::increaseRank()
{
    changeMaxHealth(maxHealth + kRankHealthIncrease);
    changeMaxEnergy(maxEnergy + kRankEnergyIncrease);
    changeAttack(attack + kRankAttackIncrease);
    changeNextrank(nextRank + kNextRankMultiplier);
    countRankUp += 1;
}

void Robot::rankUp()
{
    while (experience >= nextRank) {
        increaseRank();
    }
}

void Robot::changeNextrank(int newNextrank)
{
    if (newNextrank <= 0) {
        nextRank = 1;
        return;
    }
    nextRank = checkZero(newNextrank);
}
void Robot::changeMaxHealth(int newMaxHealth)
{
    maxHealth = checkZero(newMaxHealth);
    if (health > maxHealth)
        health = maxHealth;
}
void Robot::changeMaxEnergy(int newMaxenergy)
{
    if (newMaxenergy <= 0)
        return;
    maxEnergy = checkZero(newMaxenergy);
    if (energy > maxEnergy)
        energy = maxEnergy;
}
void Robot::changeHealth(int newHealth)
{
    if (newHealth > maxHealth)
        health = maxHealth;
    else
        health = checkZero(newHealth);
}
void Robot::changeEnergy(int newEnergy)
{
    if (newEnergy > maxEnergy)
        energy = maxEnergy;
    else
        energy = checkZero(newEnergy);
}
void Robot::changeAttack(int newAttack)
{
    attack = checkZero(newAttack);
}
void Robot::changeExperience(int newExperience)
{
    experience = checkZero(newExperience);
    rankUp();
}
int Robot::getHealth() const
{
    return health;
}

int Robot::getMaxHealth() const
{
    return maxHealth;
}

int Robot::getAttack() const
{
    return attack;
}

int Robot::getEnergy() const
{
    return energy;
}

int Robot::getMaxEnergy() const
{
    return maxEnergy;
}

int Robot::getExperience() const
{
    return experience;
}

int Robot::getNextRank() const
{
    return nextRank;
}

int Robot::getTeam() const
{
    return team;
}

int Robot::getX() const
{
    return x;
}
int Robot::getY() const
{
    return y;
}

int Robot::getcountRankUp() const
{
    return countRankUp;
}

void Robot::useRankUp()
{
    if (countRankUp > 0)
        countRankUp--;
}

void Robot::changePosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void Robot::collision(Robot &other)
{
    if (getTeam() == other.getTeam()) {
        other.changeHealth(other.getHealth() + kCollisionHealthChange);
        this->changeEnergy(this->getEnergy() - kCollisionEnergyCost);
    } else {
        other.takeDamage(attack);
        if (!other.isAlive()) {
            this->changeExperience(this->getExperience() + kCollisionExperienceReward);
        }
        this->changeEnergy(this->getEnergy() - kCollisionEnergyCost);
    }
}

bool Robot::isAlive() const
{
    return health > 0;
}

void Robot::takeDamage(int damage)
{
    damage = statuses.absorbDamage(damage);
    changeHealth(health - damage);
}

void Robot::addAbility(std::unique_ptr<Ability> ability)
{
    abilities.push_back(std::move(ability));
}

void Robot::addStatus(std::unique_ptr<Status> status)
{
    statuses.add(std::move(status));
}

bool Robot::hasStatus(int id) const
{
    return statuses.has(id);
}

void Robot::removeStatus(int id)
{
    statuses.remove(id);
}

void Robot::updateStatuses()
{
    statuses.updateAll(*this);
}

bool Robot::canMove() const
{
    if (!hasStatus(kSlowId) && energy >= kMovementEnergyCost)
        return true;
    return false;
}

Ability *Robot::getAbilityById(int id) const
{
    for (std::size_t i = 0; i < abilities.size(); i++) {
        int numId = abilities[i]->getId();
        if (numId == id)
            return abilities[i].get();
    }
    return nullptr;
}

int Robot::getAbilityCount() const
{
    return abilities.size();
}

Ability *Robot::getAbilityAt(int index) const
{
    if (index < 0 || static_cast<std::size_t>(index) >= abilities.size()) {
        return nullptr;
    }
    return abilities[index].get();
}

bool Robot::useAbility(Ability &ability, Field &field, int x, int y)
{
    if (hasStatus(kOverloadId)) {
        removeStatus(kOverloadId);
        return false;
    } else {
        return ability.use(*this, field, x, y);
    }
}

void Robot::clearStatuses()
{
    statuses.clear();
}

int Robot::getStatusCount() const
{
    return statuses.getStatusCount();
}

const Status *Robot::getStatusAt(int index) const
{
    return statuses.getStatusAt(index);
}