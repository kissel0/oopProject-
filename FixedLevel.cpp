#include "FixedLevel.h"
#include "Burning.h"
#include "Constants.h"
#include "Factory.h"
#include "Field.h"
#include "Overload.h"
#include "Shield.h"
#include "Slow.h"
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

void FixedLevel::generate(Field &field, Robot &player, Factory &factory, std::deque<Robot> &enemy, int level)
{
    readLevel(level);
    field = Field(width, height);
    for (const auto &x : obstacles) {
        field.setObstacle(x.first, x.second);
    }
    factory = Factory(kFactorySpawnInterval, factoryX, factoryY);
    field.placeFactory(factory);
    if (!field.firstMove(player, playerX, playerY)) {
        throw std::runtime_error("Некорректная позиция игрока");
    }
    for (const auto &data : statuses) {
        std::unique_ptr<Status> status;
        switch (data.statusId) {
            case kSlowId:
                status = std::make_unique<Slow>(kSlowDuration);
                break;
            case kOverloadId:
                status = std::make_unique<Overload>();
                break;
            case kBurningId:
                status = std::make_unique<Burning>(kBurningDuration, kBurningDamage);
                break;
            case kShieldId:
                status = std::make_unique<Shield>(kShieldAbsorbDamage);
                break;
        }
        field.addStatusToCell(data.x, data.y, std::move(status));
    }
    for (const auto &data : enemies) {
        enemy.push_back(factory.createEnemy(data.rank, data.abilityId));
        if (!field.firstMove(enemy.back(), data.x, data.y)) {
            throw std::runtime_error("Некорректная позиция противника");
        }
    }
}

void FixedLevel::readLevel(int level)
{
    std::string filename = "level/level" + std::to_string(level) + ".txt";
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Не удалось открыть файл уровня");
    file >> std::ws;
    if (file.eof())
        throw std::runtime_error("Файл уровня пуст");
    obstacles.clear();
    statuses.clear();
    enemies.clear();
    readSize(file);
    readPlayer(file);
    readObstacles(file);
    readStatuses(file);
    readFactory(file);
    readEnemies(file);
    std::string extra;
    if (file >> extra)
        throw std::runtime_error("Лишние данные в файле уровня");
}

void FixedLevel::readSection(std::ifstream &file, const std::string &expectedSection)
{
    std::string section;
    if (!(file >> section) || section != expectedSection) {
        throw std::runtime_error("Некорректный раздел файла: " + expectedSection);
    }
}

bool FixedLevel::checkPosition(int x, int y)
{
    return x >= 0 && x < width && y >= 0 && y < height;
}

void FixedLevel::readSize(std::ifstream &file)
{
    readSection(file, "SIZE");

    if (!(file >> width >> height)) {
        throw std::runtime_error("Не удалось считать размеры поля");
    }

    if (width < kMinFieldSize || width > kMaxFieldSize || height < kMinFieldSize || height > kMaxFieldSize) {
        throw std::runtime_error("Недопустимые размеры поля");
    }
}

void FixedLevel::readPlayer(std::ifstream &file)
{
    readSection(file, "PLAYER");

    if (!(file >> playerX >> playerY)) {
        throw std::runtime_error("Некорректные данные игрока");
    }

    if (!checkPosition(playerX, playerY)) {
        throw std::runtime_error("Некорректная позиция игрока");
    }
}

void FixedLevel::readObstacles(std::ifstream &file)
{
    readSection(file, "OBSTACLES");
    int count;
    if (!(file >> count) || count < 0 || count > width * height) {
        throw std::runtime_error("Некорректное количество препятствий");
    }
    for (int i = 0; i < count; i++) {
        int x, y;
        if (!(file >> x >> y) || !checkPosition(x, y)) {
            throw std::runtime_error("Некорректная позиция препятствия");
        }
        obstacles.push_back({x, y});
    }
}

void FixedLevel::readStatuses(std::ifstream &file)
{
    readSection(file, "STATUSES");
    int count;
    if (!(file >> count) || count < 0 || count > 2 * width * height) {
        throw std::runtime_error("Некорректное количество статусов");
    }
    for (int i = 0; i < count; i++) {
        StatusData status;
        if (!(file >> status.x >> status.y >> status.statusId)) {
            throw std::runtime_error("Не удалось считать данные статуса");
        }
        if (!checkPosition(status.x, status.y) || status.statusId < kSlowId || status.statusId > kShieldId) {
            throw std::runtime_error("Некорректные параметры статуса");
        }
        statuses.push_back(status);
    }
}

void FixedLevel::readFactory(std::ifstream &file)
{
    readSection(file, "FACTORY");
    if (!(file >> factoryX >> factoryY)) {
        throw std::runtime_error("Некорректные данные фабрики");
    }
    if (factoryX < 0 || factoryX > width - kFactorySize || factoryY < 0 || factoryY > height - kFactorySize) {
        throw std::runtime_error("Некорректная позиция фабрики");
    }
}

void FixedLevel::readEnemies(std::ifstream &file)
{
    readSection(file, "ENEMIES");
    int count;
    if (!(file >> count) || count <= 0 || count > width * height) {
        throw std::runtime_error("Некорректное количество противников");
    }
    for (int i = 0; i < count; i++) {
        EnemyData enemy;
        if (!(file >> enemy.x >> enemy.y >> enemy.rank >> enemy.abilityId)) {
            throw std::runtime_error("Не удалось считать данные противника");
        }
        if (!checkPosition(enemy.x, enemy.y) || enemy.rank < 1 ||
            (enemy.abilityId != kHealId && enemy.abilityId != kTeleportationId)) {
            throw std::runtime_error("Некорректные параметры противника");
        }
        enemies.push_back(enemy);
    }
}