#pragma once
#include <string>
#include <vector>

struct AbilityData {
    int id;
    std::vector<int> parameters;
};

struct StatusData {
    int id;
    std::vector<int> parameters;
};

struct PositionData {
    int x;
    int y;
};

struct RobotData {
    int health;
    int maxHealth;
    int energy;
    int maxEnergy;
    int attack;
    int experience;
    int nextRank;
    int countRankUp;
    int team;
    int x;
    int y;

    std::vector<AbilityData> abilities;
    std::vector<StatusData> statuses;
};

struct FactoryData {
    int x;
    int y;
    int interval;
};

struct CellStatusData {
    int x;
    int y;
    std::vector<StatusData> statuses;
};

struct SaveData {
    std::string mode;
    std::string phase;
    int currentLevel;
    int turnNum;
    int visualMode;
    int width;
    int height;
    FactoryData factory;
    RobotData player;
    std::vector<RobotData> enemies;
    std::vector<PositionData> obstacles;
    std::vector<CellStatusData> cellStatuses;
};