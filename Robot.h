#pragma once
#include "Ability.h"
#include "Status.h"
#include "StatusList.h"
#include <memory>
#include <vector>


class Field;
class Robot {
private:
    int maxHealth;
    int maxEnergy;
    int nextRank;
    int health;
    int attack;
    int energy;
    int experience;
    int team;
    int x;
    int y;
    int countRankUp;

    int checkZero(int characteristic);
    void rankUp();
    void changeNextrank(int newNextRank);
    void changeMaxHealth(int newMaxHealth);
    void changeMaxEnergy(int newMaxEnergy); //  вернсь сюда потом
    std::vector<std::unique_ptr<Ability>> abilities;
    StatusList statuses;

public:
    Robot(int health, int maxHealth, int attack, int energy, int maxEnergy, int experience, int nextRank,
          int team, int countRankUp = 0);
    void changeHealth(int newHealth);
    void changeEnergy(int newEnergy);
    void changeAttack(int newAttack);
    void changeExperience(int newExperience);

    int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getExperience() const;
    int getNextRank() const;
    int getTeam() const;
    int getX() const;
    int getY() const;
    int getcountRankUp() const;
    void useRankUp();
    void increaseRank();

    void changePosition(int newX, int newY);
    void collision(Robot &other);
    bool isAlive() const;
    void takeDamage(int damage);

    void addAbility(std::unique_ptr<Ability> ability);
    void addStatus(std::unique_ptr<Status> status);
    bool hasStatus(int id) const;
    void removeStatus(int id);
    Ability *getAbilityById(int id) const;
    int getAbilityCount() const;
    Ability *getAbilityAt(int index) const;
    bool useAbility(Ability &ability, Field &field, int x, int y);
    void updateStatuses();
    bool canMove() const;
    void clearStatuses();
    int getStatusCount() const;
    const Status *getStatusAt(int index) const;
};