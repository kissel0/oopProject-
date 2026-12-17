#include "Constants.h"
#include "Teleportation.h"
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>


template <typename LevelGenerator, int LevelCount>
Game<LevelGenerator, LevelCount>::Game(int width, int height)
    : field(width, height),
      playRobot{kPlayerInitialHealth, kPlayerMaxHealth,         kPlayerInitialAttack,   kPlayerInitialEnergy,
                kPlayerMaxEnergy,     kPlayerInitialExperience, kPlayerInitialNextRank, kPlayerTeamId},
      factory{kFactorySpawnInterval, 0, field.getHeight() - 2}, generator{}, turnNum{0},
      currentLevel{kInitialLevel}, phase{"INITIAL_ABILITY"}
{
}

template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::initializeLevel()
{
    generator.generate(field, playRobot, factory, enemy, currentLevel);
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::chooseInitialAbility(int abilityId)
{
    if (phase != "INITIAL_ABILITY")
        return false;
    if (!addAbility(abilityId))
        return false;
    phase = "START_TURN";
    return true;
}

template <typename LevelGenerator, int LevelCount>
const std::string &Game<LevelGenerator, LevelCount>::getPhase() const
{
    return phase;
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::restorePhase(const std::string &restoredPhase)
{
    if (restoredPhase != "INITIAL_ABILITY" && restoredPhase != "PLAYER" && restoredPhase != "RANK_UP")
        return false;
    phase = restoredPhase;
    return true;
}

template <typename LevelGenerator, int LevelCount> bool Game<LevelGenerator, LevelCount>::advance()
{
    while (phase != "FINISHED") {
        if (phase == "INITIAL_ABILITY")
            return false;

        if (phase == "START_TURN") {
            if (isGameOver()) {
                phase = "FINISHED";
                return false;
            }
            if (processPlayerTurn() && enemyIsAlive())
                phase = "PLAYER";
            else
                phase = "RANK_UP";
        } else if (phase == "PLAYER") {
            if (playRobot.isAlive() && enemyIsAlive())
                return false;
            phase = "RANK_UP";
        } else if (phase == "RANK_UP") {
            if (playRobot.isAlive() && playRobot.getcountRankUp() > 0)
                return false;

            finishTurn();
            if (isGameOver())
                phase = "FINISHED";
            else
                phase = "START_TURN";
            return true;
        }
    }
    return false;
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::addAbility(int abilityId)
{
    switch (abilityId) {
        case kAroundStrikeId:
            playRobot.addAbility(std::make_unique<AroundStrike>(kAroundStrikeRadius, kAroundStrikeDamage,
                                                                kAroundStrikeEnergyCost));
            return true;
        case kLongStrikeId:
            playRobot.addAbility(
                std::make_unique<LongStrike>(kLongStrikeRadius, kLongStrikeDamage, kLongStrikeEnergyCost));
            return true;
        case kHealId:
            playRobot.addAbility(std::make_unique<Heal>(kHealthUP, kHealEnergyCost));
            return true;
        case kTeleportationId:
            playRobot.addAbility(std::make_unique<Teleportation>(kTeleportRange, kTeleportEnergyCost));
            return true;
        default:
            return false;
    }
}

template <typename LevelGenerator, int LevelCount>
std::vector<std::pair<int, std::string>> Game<LevelGenerator, LevelCount>::getPlayerAbilities()
{
    std::vector<std::pair<int, std::string>> abilities;

    for (int i = 0; i < playRobot.getAbilityCount(); i++) {
        Ability *ability = playRobot.getAbilityAt(i);
        abilities.push_back({ability->getId(), ability->getName()});
    }

    return abilities;
}


template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::playerAbilityStep(int numAbility, int x, int y)
{
    if (phase != "PLAYER")
        return false;
    Ability *ability = playRobot.getAbilityById(numAbility);

    if (ability == nullptr) {
        return false;
    }
    if (!playRobot.useAbility(*ability, field, x, y)) {
        return false;
    }
    field.removeDeadRobots();
    return true;
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::playerStep(Command command)
{
    if (phase != "PLAYER")
        return false;
    if (command == Command::EndTurn) {
        phase = "RANK_UP";
        return true;
    }
    int x = playRobot.getX();
    int y = playRobot.getY();
    switch (command) {
        case Command::MoveUp:
            y--;
            break;
        case Command::MoveDown:
            y++;
            break;
        case Command::MoveLeft:
            x--;
            break;
        case Command::MoveRight:
            x++;
            break;
        default:
            return false;
    }
    if (!playRobot.canMove())
        return false;
    if (!field.moveRobot(playRobot, x, y))
        return false;
    phase = "RANK_UP";
    return true;
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::useEnemyAbility(Robot &enemyRobot)
{
    Ability *ability = enemyRobot.getAbilityAt(0);
    if (ability == nullptr) {
        return false;
    }
    if (ability->getId() == kHealId) {
        if (enemyRobot.getHealth() < enemyRobot.getMaxHealth()) {
            enemyRobot.useAbility(*ability, field, 0, 0);
        }
        return false;
    }
    if (ability->getId() == kTeleportationId && rand() % 100 < kEnemyTeleportChancePercent) {
        int newX = enemyRobot.getX() + rand() % (2 * kTeleportRange + 1) - kTeleportRange;
        int newY = enemyRobot.getY() + rand() % (2 * kTeleportRange + 1) - kTeleportRange;
        return enemyRobot.useAbility(*ability, field, newX, newY);
    }
    return false;
}


template <typename LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::walkEnemy(Robot &enemyRobot)
{
    bool moved = false;
    for (int attempt = 0; attempt < kMaxEnemyMoveAttempts && !moved; attempt++) {
        int direction = rand() % kMovementDirectionCount;
        int newX = enemyRobot.getX() + kMovementDirections[direction][0];
        int newY = enemyRobot.getY() + kMovementDirections[direction][1];
        moved = field.moveRobot(enemyRobot, newX, newY);
    }
}

template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::computerStep()
{
    for (size_t i = 0; i < enemy.size(); i++) {
        if (!enemy[i].isAlive())
            continue;
        bool isSlowed = enemy[i].hasStatus(kSlowId);
        enemy[i].updateStatuses();
        if (!enemy[i].isAlive())
            continue;
        if (isSlowed)
            continue;
        bool moved = useEnemyAbility(enemy[i]);
        if (!moved)
            walkEnemy(enemy[i]);
    }
    field.removeDeadRobots();
}


template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::recoverEnergy()
{
    if (playRobot.getEnergy() < playRobot.getMaxEnergy())
        playRobot.changeEnergy(playRobot.getEnergy() + kEnergyRecoveryAmount);
    for (size_t i = 0; i < enemy.size(); i++) {
        if (enemy[i].isAlive()) {
            if (enemy[i].getEnergy() < enemy[i].getMaxEnergy()) {
                enemy[i].changeEnergy(enemy[i].getEnergy() + kEnergyRecoveryAmount);
            }
        }
    }
}

template <typename LevelGenerator, int LevelCount> bool Game<LevelGenerator, LevelCount>::enemyIsAlive() const
{
    for (size_t i = 0; i < enemy.size(); i++) {
        if (enemy[i].isAlive())
            return true;
    }
    return false;
}

template <typename LevelGenerator, int LevelCount>
std::vector<std::pair<int, std::string>> Game<LevelGenerator, LevelCount>::unlockAbility()
{
    std::vector<std::pair<int, std::string>> newAbilities;
    for (int i = 1; i <= kAbilityCount; i++) {
        if (!playRobot.getAbilityById(i)) {
            switch (i) {
                case kAroundStrikeId:
                    newAbilities.push_back({kAroundStrikeId, "Удар вокруг"});
                    break;
                case kLongStrikeId:
                    newAbilities.push_back({kLongStrikeId, "Дальний удар"});
                    break;
                case kHealId:
                    newAbilities.push_back({kHealId, "Лечение"});
                    break;
                case kTeleportationId:
                    newAbilities.push_back({kTeleportationId, "Телепортация"});
                    break;
            }
        }
    }
    return newAbilities;
}

template <typename LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::processRankUps(int abilityId)
{
    if (phase != "RANK_UP" || playRobot.getcountRankUp() <= 0)
        return false;
    auto newAbilities = unlockAbility();
    if (!newAbilities.empty()) {
        if (playRobot.getAbilityById(abilityId) != nullptr)
            return false;
        if (!addAbility(abilityId))
            return false;
    } else {
        Ability *ability = playRobot.getAbilityById(abilityId);
        if (ability == nullptr)
            return false;
        ability->update();
    }
    playRobot.useRankUp();
    return true;
}

template <typename LevelGenerator, int LevelCount> bool Game<LevelGenerator, LevelCount>::processPlayerTurn()
{
    bool isSlowed = playRobot.hasStatus(kSlowId);
    playRobot.updateStatuses();
    field.removeDeadRobots();
    if (!playRobot.isAlive()) {
        return false;
    }
    if (isSlowed) {
        return false;
    }
    return true;
}

template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::processEnemyTurn()
{
    if (factory.isInterval(turnNum) && turnNum != 0) {
        enemy.push_back(factory.createEnemy(currentLevel));
        if (!field.PlaceFactoryEnemy(enemy.back(), factory))
            enemy.pop_back();
    }
    computerStep();
}

template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::nextLevel()
{
    field = Field(field.getWidth(), field.getHeight());
    enemy.clear();
    turnNum = 0;
    currentLevel++;
    playRobot.changeEnergy(playRobot.getMaxEnergy());
    playRobot.clearStatuses();
    initializeLevel();
}

template <typename LevelGenerator, int LevelCount> bool Game<LevelGenerator, LevelCount>::isVictory() const
{
    if (playRobot.isAlive() && LevelCount != 0 && currentLevel == LevelCount && !enemyIsAlive()) {
        return true;
    }
    return false;
}

template <typename LevelGenerator, int LevelCount> bool Game<LevelGenerator, LevelCount>::isGameOver() const
{
    if (!playRobot.isAlive() || isVictory())
        return true;
    return false;
}

template <typename LevelGenerator, int LevelCount>
int Game<LevelGenerator, LevelCount>::getCurrentLevel() const
{
    return currentLevel;
}

template <typename LevelGenerator, int LevelCount> void Game<LevelGenerator, LevelCount>::finishTurn()
{
    if (isGameOver())
        return;
    if (enemyIsAlive())
        processEnemyTurn();
    if (isGameOver())
        return;
    if (!enemyIsAlive())
        nextLevel();
    else {
        recoverEnergy();
        turnNum++;
    }
}


template <typename LevelGenerator, int LevelCount>
const Field &Game<LevelGenerator, LevelCount>::getField() const
{
    return field;
}

template <typename LevelGenerator, int LevelCount>
const Robot &Game<LevelGenerator, LevelCount>::getPlayer() const
{
    return playRobot;
}

template <typename LevelGenerator, int LevelCount>
const std::deque<Robot> &Game<LevelGenerator, LevelCount>::getEnemies() const
{
    return enemy;
}

template <typename LevelGenerator, int LevelCount>
const Factory &Game<LevelGenerator, LevelCount>::getFactory() const
{
    return factory;
}

template <typename LevelGenerator, int LevelCount> int Game<LevelGenerator, LevelCount>::getTurnNum() const
{
    return turnNum;
}

template <typename LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::restoreState(Field &&restoredField, Robot &&restoredPlayer,
                                                    Factory restoredFactory,
                                                    std::deque<Robot> &&restoredEnemies, int restoredTurn,
                                                    int restoredLevel)
{
    field = std::move(restoredField);
    playRobot = std::move(restoredPlayer);
    factory = restoredFactory;
    enemy = std::move(restoredEnemies);
    turnNum = restoredTurn;
    currentLevel = restoredLevel;
    field.placeFactory(factory);
    field.firstMove(playRobot, playRobot.getX(), playRobot.getY());
    for (Robot &robot : enemy) {
        field.firstMove(robot, robot.getX(), robot.getY());
    }
}
