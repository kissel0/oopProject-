#pragma once
#include "Ability.h"
#include "AroundStrike.h"
#include "Command.h"
#include "Constants.h"
#include "Factory.h"
#include "Field.h"
#include "Heal.h"
#include "LongStrike.h"
#include "RandomLevel.h"
#include "Robot.h"
#include <deque>
#include <memory>
#include <string>
#include <utility>
#include <vector>


template <typename LevelGenerator, int LevelCount> class Game {
private:
    Field field;
    Robot playRobot;
    Factory factory;
    LevelGenerator generator;
    std::deque<Robot> enemy;
    int turnNum;
    int currentLevel;
    std::string phase;
    bool addAbility(int abilityId);
    void nextLevel();
    void computerStep();
    void recoverEnergy();
    bool useEnemyAbility(Robot &enemyRobot);
    void walkEnemy(Robot &enemyRobot);
    bool processPlayerTurn();
    void processEnemyTurn();
    void finishTurn();

public:
    Game(int width = kFieldSize, int height = kFieldSize);
    bool enemyIsAlive() const;
    bool advance();
    const std::string &getPhase() const;
    bool restorePhase(const std::string &restoredPhase);
    bool chooseInitialAbility(int abilityId);
    std::vector<std::pair<int, std::string>> getPlayerAbilities();
    std::vector<std::pair<int, std::string>> unlockAbility();
    bool playerStep(Command command);
    bool processRankUps(int abilityId);
    const Field &getField() const;
    const Robot &getPlayer() const;
    bool playerAbilityStep(int numAbility, int x = 0, int y = 0);
    bool isGameOver() const;
    bool isVictory() const;
    int getCurrentLevel() const;
    const std::deque<Robot> &getEnemies() const;
    const Factory &getFactory() const;
    int getTurnNum() const;
    void initializeLevel();
    void restoreState(Field &&restoredField, Robot &&restoredPlayer, Factory restoredFactory,
                      std::deque<Robot> &&restoredEnemies, int restoredTurn, int restoredLevel);
};
#include "Game.tpp"
