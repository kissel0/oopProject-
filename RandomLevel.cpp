#include "RandomLevel.h"
#include "Burning.h"
#include "Constants.h"
#include "Factory.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"
#include "Shield.h"
#include "Slow.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <utility>

RandomLevel::RandomLevel() : obstacleCount{kObstacleCount} {}

void RandomLevel::generateObstacles(Field &field)
{
    for (int i = 0; i < obstacleCount; i++) {
        field.setObstacle(1 + rand() % (field.getWidth() - 2), 1 + rand() % (field.getHeight() - 2));
    }
}

void RandomLevel::generateStatuses(Field &field, int level)
{
    int difficulty = std::min(level - 1, kMaxStatusDifficulty);
    int chanceZero = 60 - difficulty * 10;
    int chanceOne = 30 + difficulty * 5;
    for (int i = 0; i < field.getWidth(); i++) {
        for (int j = 0; j < field.getHeight(); j++) {
            int count;
            int randNUm = rand() % 100;
            if (randNUm <= chanceZero) {
                count = 0;
            } else if (randNUm < chanceZero + chanceOne) {
                count = 1;
            } else {
                count = 2;
            }
            while (field.getCell(i, j).getStatusCount() < count) {
                int statusNum = 1 + rand() % kStatusCount;
                std::unique_ptr<Status> status;
                switch (statusNum) {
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

                if (!field.getCell(i, j).hasStatus(status->getId())) {
                    field.addStatusToCell(i, j, std::move(status));
                }
            }
        }
    }
}

void RandomLevel::generate(Field &field, Robot &player, Factory &factory, std::deque<Robot> &enemy, int level)
{
    generateObstacles(field);
    generateStatuses(field, level);
    int width = field.getWidth();
    int height = field.getHeight();
    for (int i = 0; i < kInitialEnemyCount; i++) {
        enemy.push_back(factory.createEnemy(level));
    }
    for (size_t i = 0; i < enemy.size(); i++) {
        field.firstMove(enemy[i], width - 1, height - 1 - i);
    }
    field.firstMove(player, 0, 0);
    field.placeFactory(factory);
}