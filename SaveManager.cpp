#include "SaveManager.h"
#include "AroundStrike.h"
#include "Burning.h"
#include "Constants.h"
#include "Factory.h"
#include "Field.h"
#include "Heal.h"
#include "LongStrike.h"
#include "Overload.h"
#include "Shield.h"
#include "Slow.h"
#include "Teleportation.h"
#include <utility>

RobotData SaveManager::collectRobotData(const Robot &robot)
{
    RobotData data{};
    data.health = robot.getHealth();
    data.maxHealth = robot.getMaxHealth();
    data.energy = robot.getEnergy();
    data.maxEnergy = robot.getMaxEnergy();
    data.attack = robot.getAttack();
    data.experience = robot.getExperience();
    data.nextRank = robot.getNextRank();
    data.countRankUp = robot.getcountRankUp();
    data.team = robot.getTeam();
    data.x = robot.getX();
    data.y = robot.getY();

    for (int i = 0; i < robot.getAbilityCount(); i++) {
        const Ability *ability = robot.getAbilityAt(i);
        data.abilities.push_back({ability->getId(), ability->getParameters()});
    }

    for (int i = 0; i < robot.getStatusCount(); i++) {
        const Status *status = robot.getStatusAt(i);
        data.statuses.push_back({status->getId(), status->getParameters()});
    }
    return data;
}

void SaveManager::saveAbility(std::ofstream &file, const AbilityData &ability)
{
    file << ability.id << " " << ability.parameters.size();
    for (int parameter : ability.parameters) {
        file << " " << parameter;
    }
    file << '\n';
}

void SaveManager::saveStatus(std::ofstream &file, const StatusData &status)
{
    file << status.id << " " << status.parameters.size();
    for (int parameter : status.parameters) {
        file << " " << parameter;
    }
    file << '\n';
}

void SaveManager::saveRobot(std::ofstream &file, const RobotData &robot)
{
    file << robot.health << " " << robot.maxHealth << " " << robot.energy << " " << robot.maxEnergy << " "
         << robot.attack << " " << robot.experience << " " << robot.nextRank << " " << robot.countRankUp
         << " " << robot.team << " " << robot.x << " " << robot.y << '\n';
    file << "ABILITIES " << robot.abilities.size() << '\n';
    for (const AbilityData &ability : robot.abilities) {
        saveAbility(file, ability);
    }
    file << "STATUSES " << robot.statuses.size() << '\n';
    for (const StatusData &status : robot.statuses) {
        saveStatus(file, status);
    }
}

bool SaveManager::save(const std::string &filename, const SaveData &data)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;
    file << "MODE " << data.mode << '\n';
    file << "LEVEL " << data.currentLevel << '\n';
    file << "TURN " << data.turnNum << '\n';
    file << "SIZE " << data.width << " " << data.height << '\n';
    file << "VISUAL " << data.visualMode << '\n';
    file << "PHASE " << data.phase << '\n';
    file << "FACTORY " << data.factory.x << " " << data.factory.y << " " << data.factory.interval << '\n';
    file << "OBSTACLES " << data.obstacles.size() << '\n';

    for (const PositionData &obstacle : data.obstacles) {
        file << obstacle.x << " " << obstacle.y << '\n';
    }
    file << "CELL_STATUSES " << data.cellStatuses.size() << '\n';

    for (const CellStatusData &cell : data.cellStatuses) {
        file << cell.x << " " << cell.y << " " << cell.statuses.size() << '\n';

        for (const StatusData &status : cell.statuses) {
            saveStatus(file, status);
        }
    }
    file << "PLAYER\n";
    saveRobot(file, data.player);
    file << "ENEMIES " << data.enemies.size() << '\n';
    for (const RobotData &enemy : data.enemies) {
        saveRobot(file, enemy);
    }
    file.close();
    if (file.fail()) {
        return false;
    }
    return true;
}

bool SaveManager::loadAbility(std::ifstream &file, AbilityData &ability)
{
    int count;
    if (!(file >> ability.id >> count))
        return false;
    if (ability.id < kAroundStrikeId || ability.id > kTeleportationId)
        return false;
    if ((ability.id == kAroundStrikeId || ability.id == kLongStrikeId) && count != 3)
        return false;
    if ((ability.id == kHealId || ability.id == kTeleportationId) && count != 2)
        return false;
    ability.parameters.clear();
    for (int i = 0; i < count; i++) {
        int parameter;
        if (!(file >> parameter))
            return false;
        ability.parameters.push_back(parameter);
    }
    return true;
}

bool SaveManager::loadStatus(std::ifstream &file, StatusData &status)
{
    int count;
    if (!(file >> status.id >> count))
        return false;
    if (status.id < kSlowId || status.id > kShieldId)
        return false;
    if ((status.id == kSlowId || status.id == kShieldId) && count != 1)
        return false;
    if (status.id == kOverloadId && count != 1)
        return false;
    if (status.id == kBurningId && count != 2)
        return false;
    status.parameters.clear();
    for (int i = 0; i < count; i++) {
        int parameter;
        if (!(file >> parameter))
            return false;
        status.parameters.push_back(parameter);
    }
    return true;
}

bool SaveManager::loadRobot(std::ifstream &file, RobotData &robot)
{
    if (!(file >> robot.health >> robot.maxHealth >> robot.energy >> robot.maxEnergy >> robot.attack >>
          robot.experience >> robot.nextRank >> robot.countRankUp >> robot.team >> robot.x >> robot.y)) {
        return false;
    }
    std::string label;
    if (robot.health <= 0 || robot.health > robot.maxHealth)
        return false;
    if (robot.maxEnergy <= 0 || robot.energy < 0 || robot.energy > robot.maxEnergy)
        return false;
    if (robot.attack <= 0)
        return false;
    if (robot.experience < 0 || robot.nextRank <= robot.experience)
        return false;
    if (robot.countRankUp < 0)
        return false;
    int count;
    if (!(file >> label >> count) || label != "ABILITIES")
        return false;
    if (count < 0 || count > kAbilityCount)
        return false;
    robot.abilities.clear();
    for (int i = 0; i < count; i++) {
        AbilityData ability{};
        if (!loadAbility(file, ability))
            return false;
        robot.abilities.push_back(ability);
    }
    if (!(file >> label >> count) || label != "STATUSES")
        return false;
    if (count < 0 || count > kStatusCount)
        return false;
    robot.statuses.clear();
    for (int i = 0; i < count; i++) {
        StatusData status{};
        if (!loadStatus(file, status))
            return false;
        robot.statuses.push_back(status);
    }
    return true;
}

bool SaveManager::load(const std::string &filename, SaveData &data)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;
    SaveData temp{};
    std::string label;
    int count;
    int maxCount = kMaxFieldSize * kMaxFieldSize;
    if (!(file >> label >> temp.mode) || label != "MODE" || !(file >> label >> temp.currentLevel) ||
        label != "LEVEL" || !(file >> label >> temp.turnNum) || label != "TURN" ||
        !(file >> label >> temp.width >> temp.height) || label != "SIZE" ||
        !(file >> label >> temp.visualMode) || label != "VISUAL" || !(file >> label >> temp.phase) ||
        label != "PHASE" || !(file >> label >> temp.factory.x >> temp.factory.y >> temp.factory.interval) ||
        label != "FACTORY") {
        return false;
    }
    if (!(file >> label >> count) || label != "OBSTACLES" || count < 0 || count > maxCount)
        return false;
    for (int i = 0; i < count; i++) {
        PositionData obstacle{};
        if (!(file >> obstacle.x >> obstacle.y))
            return false;
        temp.obstacles.push_back(obstacle);
    }
    if (!(file >> label >> count) || label != "CELL_STATUSES" || count < 0 || count > maxCount)
        return false;
    for (int i = 0; i < count; i++) {
        CellStatusData cell{};
        int statusCount;
        if (!(file >> cell.x >> cell.y >> statusCount) || statusCount < 1 || statusCount > 2)
            return false;
        for (int j = 0; j < statusCount; j++) {
            StatusData status{};
            if (!loadStatus(file, status))
                return false;
            cell.statuses.push_back(status);
        }
        temp.cellStatuses.push_back(cell);
    }

    if (!(file >> label) || label != "PLAYER" || !loadRobot(file, temp.player))
        return false;
    if (!(file >> label >> count) || label != "ENEMIES" || count < 0 || count > maxCount)
        return false;
    for (int i = 0; i < count; i++) {
        RobotData enemy{};
        if (!loadRobot(file, enemy))
            return false;
        temp.enemies.push_back(enemy);
    }
    file >> std::ws;
    if (!file.eof() || file.bad())
        return false;
    if (!validateData(temp))
        return false;
    data = temp;
    return true;
}

std::unique_ptr<Ability> SaveManager::restoreAbility(const AbilityData &data)
{
    switch (data.id) {
        case kAroundStrikeId:
            return std::make_unique<AroundStrike>(data.parameters[0], data.parameters[1], data.parameters[2]);
        case kLongStrikeId:
            return std::make_unique<LongStrike>(data.parameters[0], data.parameters[1], data.parameters[2]);
        case kHealId:
            return std::make_unique<Heal>(data.parameters[0], data.parameters[1]);
        case kTeleportationId:
            return std::make_unique<Teleportation>(data.parameters[0], data.parameters[1]);
        default:
            return nullptr;
    }
}

std::unique_ptr<Status> SaveManager::restoreStatus(const StatusData &data)
{
    switch (data.id) {
        case kSlowId:
            return std::make_unique<Slow>(data.parameters[0]);
        case kOverloadId:
            return std::make_unique<Overload>();
        case kBurningId:
            return std::make_unique<Burning>(data.parameters[0], data.parameters[1]);
        case kShieldId:
            return std::make_unique<Shield>(data.parameters[0]);
        default:
            return nullptr;
    }
}

std::unique_ptr<Robot> SaveManager::restoreRobot(const RobotData &data)
{
    auto robot =
        std::make_unique<Robot>(data.health, data.maxHealth, data.attack, data.energy, data.maxEnergy,
                                data.experience, data.nextRank, data.team, data.countRankUp);
    robot->changePosition(data.x, data.y);
    for (const AbilityData &abilityData : data.abilities) {
        auto ability = restoreAbility(abilityData);
        if (ability == nullptr)
            return nullptr;
        robot->addAbility(std::move(ability));
    }

    for (const StatusData &statusData : data.statuses) {
        auto status = restoreStatus(statusData);
        if (status == nullptr)
            return nullptr;
        robot->addStatus(std::move(status));
    }
    return robot;
}

std::unique_ptr<Field> SaveManager::restoreField(const SaveData &data)
{
    auto field = std::make_unique<Field>(data.width, data.height);
    for (const PositionData &obstacle : data.obstacles) {
        field->setObstacle(obstacle.x, obstacle.y);
    }
    for (const CellStatusData &cell : data.cellStatuses) {
        for (const StatusData &statusData : cell.statuses) {
            auto status = restoreStatus(statusData);
            if (status == nullptr)
                return nullptr;
            field->addStatusToCell(cell.x, cell.y, std::move(status));
        }
    }
    return field;
}

bool SaveManager::validateData(const SaveData &data)
{
    if (data.mode != "RANDOM" && data.mode != "ENDLESS" && data.mode != "FIXED")
        return false;
    if (data.mode == "RANDOM" && data.currentLevel > kLevelCount)
        return false;
    if (data.mode == "FIXED" && data.currentLevel > kFixedLevelCount)
        return false;
    if (data.phase != "INITIAL_ABILITY" && data.phase != "PLAYER" && data.phase != "RANK_UP")
        return false;
    if (data.visualMode < 1 || data.visualMode > kVisualModeCount)
        return false;
    if (data.width < kMinFieldSize || data.width > kMaxFieldSize || data.height < kMinFieldSize ||
        data.height > kMaxFieldSize)
        return false;
    if (data.factory.interval <= 0)
        return false;

    if (data.factory.x < 0 || data.factory.x > data.width - kFactorySize || data.factory.y < 0 ||
        data.factory.y > data.height - kFactorySize)
        return false;

    bool occupied[kMaxFieldSize][kMaxFieldSize]{};
    for (int i = 0; i < kFactorySize; i++) {
        for (int j = 0; j < kFactorySize; j++) {
            occupied[data.factory.x + i][data.factory.y + j] = true;
        }
    }

    for (const PositionData &obstacle : data.obstacles) {
        if (obstacle.x < 0 || obstacle.x >= data.width || obstacle.y < 0 || obstacle.y >= data.height)
            return false;
        if (occupied[obstacle.x][obstacle.y])
            return false;
        occupied[obstacle.x][obstacle.y] = true;
    }

    if (data.player.team != kPlayerTeamId) return false;
    if (data.player.x < 0 || data.player.x >= data.width ||
        data.player.y < 0 || data.player.y >= data.height)
        return false;
    if (occupied[data.player.x][data.player.y]) return false;
    occupied[data.player.x][data.player.y] = true;
    for (const RobotData &enemy : data.enemies) {
        if (enemy.team != kEnemyTeamId)
            return false;
        if (enemy.x < 0 || enemy.x >= data.width ||
            enemy.y < 0 || enemy.y >= data.height)
            return false;
        if (occupied[enemy.x][enemy.y])
            return false;
        occupied[enemy.x][enemy.y] = true;
        if (enemy.abilities.size() != 1)
            return false;
        if (enemy.abilities[0].id != kHealId &&
            enemy.abilities[0].id != kTeleportationId)
            return false;
    }
    bool statusCells[kMaxFieldSize][kMaxFieldSize]{};
    for (const CellStatusData &cell : data.cellStatuses) {
        if (cell.x < 0 || cell.x >= data.width || cell.y < 0 || cell.y >= data.height)
            return false;
        if (statusCells[cell.x][cell.y])
            return false;
        statusCells[cell.x][cell.y] = true;
    }
    return true;
}