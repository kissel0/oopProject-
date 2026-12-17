#pragma once

// Размер игрового поля
constexpr int kMinFieldSize = 4;
constexpr int kMaxFieldSize = 20;
constexpr int kFieldSize = 12;


// Генерация препятствий
constexpr int kObstacleCount = 8;

// Завод роботов
constexpr int kFactorySize = 2;
constexpr int kFactorySpawnInterval = 4;

// Начальные характеристики игрока
constexpr int kPlayerInitialHealth = 100;
constexpr int kPlayerMaxHealth = 150;
constexpr int kPlayerInitialAttack = 20;
constexpr int kPlayerInitialEnergy = 100;
constexpr int kPlayerMaxEnergy = 100;
constexpr int kPlayerInitialExperience = 0;
constexpr int kPlayerInitialNextRank = 10;
constexpr int kPlayerTeamId = 1;

// Начальные характеристики противников
constexpr int kEnemyInitialHealth = 20;
constexpr int kEnemyMaxHealth = 20;
constexpr int kEnemyInitialAttack = 10;
constexpr int kEnemyInitialEnergy = 80;
constexpr int kEnemyMaxEnergy = 80;
constexpr int kEnemyInitialExperience = 0;
constexpr int kEnemyInitialNextRank = 50;
constexpr int kEnemyTeamId = 2;
constexpr int kInitialEnemyCount = 3;

// Повышение ранга
constexpr int kRankHealthIncrease = 10;
constexpr int kRankEnergyIncrease = 10;
constexpr int kRankAttackIncrease = 10;
constexpr int kNextRankMultiplier = 10;

// Взаимодействие роботов
constexpr int kCollisionHealthChange = 10;
constexpr int kCollisionEnergyCost = 10;
constexpr int kCollisionExperienceReward = 10;

// Энергия
constexpr int kMovementEnergyCost = 5;
constexpr int kEnergyRecoveryAmount = 10;

// Направления движения
constexpr int kMovementDirectionCount = 4;
constexpr int kMovementDirections[kMovementDirectionCount][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

// Удар вокруг
constexpr int kAroundStrikeRadius = 1;
constexpr int kAroundStrikeDamage = 20;
constexpr int kAroundStrikeEnergyCost = 20;

// Дальний удар
constexpr int kLongStrikeRadius = 3;
constexpr int kLongStrikeDamage = 30;
constexpr int kLongStrikeEnergyCost = 30;

// Лечение
constexpr int kHealthUP = 20;
constexpr int kHealEnergyCost = 10;

// Телепортация
constexpr int kTeleportRange = 5;
constexpr int kTeleportEnergyCost = 10;

// Компьютерный ход
constexpr int kMaxEnemyMoveAttempts = 10;
constexpr int kEnemyTeleportChancePercent = 50;

// Статусы
constexpr int kSlowDuration = 1;
constexpr int kBurningDuration = 2;
constexpr int kBurningDamage = 5;
constexpr int kShieldAbsorbDamage = 10;

// Уровни
constexpr int kInitialLevel = 1;
constexpr int kLevelCount = 3;
constexpr int kFixedLevelCount = 1;
constexpr int kMaxStatusDifficulty = 5;

// команды
constexpr int kCommandCount = 15;
constexpr char kKeyBindingsFile[] = "keybindings.txt";

// визуализация
constexpr int kVisualModeCount = 4;
constexpr int kVisualEntityCount = 7;
constexpr char kVisualFile[] = "visual.txt";

// Идентификаторы способностей
constexpr int kAroundStrikeId = 1;
constexpr int kLongStrikeId = 2;
constexpr int kHealId = 3;
constexpr int kTeleportationId = 4;
constexpr int kAbilityCount = 4;

// Идентификаторы статусов
constexpr int kSlowId = 1;
constexpr int kOverloadId = 2;
constexpr int kBurningId = 3;
constexpr int kShieldId = 4;
constexpr int kStatusCount = 4;