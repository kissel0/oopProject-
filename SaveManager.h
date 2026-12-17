#pragma once
#include "AroundStrike.h"
#include "Burning.h"
#include "Game.h"
#include "Heal.h"
#include "LongStrike.h"
#include "Overload.h"
#include "Robot.h"
#include "SaveData.h"
#include "Shield.h"
#include "Slow.h"
#include "Teleportation.h"
#include <deque>
#include <fstream>
#include <memory>
#include <string>
#include <utility>

class SaveManager {
private:
    RobotData collectRobotData(const Robot &robot);
    void saveAbility(std::ofstream &file, const AbilityData &ability);
    void saveStatus(std::ofstream &file, const StatusData &status);
    void saveRobot(std::ofstream &file, const RobotData &robot);
    bool loadAbility(std::ifstream &file, AbilityData &ability);
    bool loadStatus(std::ifstream &file, StatusData &status);
    bool loadRobot(std::ifstream &file, RobotData &robot);
    std::unique_ptr<Ability> restoreAbility(const AbilityData &data);
    std::unique_ptr<Status> restoreStatus(const StatusData &data);
    std::unique_ptr<Robot> restoreRobot(const RobotData &data);
    std::unique_ptr<Field> restoreField(const SaveData &data);

public:
    template <typename LevelGenerator, int LevelCount>
    SaveData collectData(const Game<LevelGenerator, LevelCount> &game, int visualMode,
                         const std::string &phase, const std::string &mode);

    bool save(const std::string &filename, const SaveData &data);
    bool load(const std::string &filename, SaveData &data);
    template <typename LevelGenerator, int LevelCount>
    std::unique_ptr<Game<LevelGenerator, LevelCount>> restoreGame(const SaveData &data);
    bool validateData(const SaveData &data);
};

#include "SaveManager.tpp"