template <typename LevelGenerator, int LevelCount>
SaveData SaveManager::collectData(const Game<LevelGenerator, LevelCount> &game, int visualMode,
                                  const std::string &phase, const std::string &mode)
{
    SaveData data{};
    data.mode = mode;
    data.currentLevel = game.getCurrentLevel();
    data.turnNum = game.getTurnNum();
    data.visualMode = visualMode;
    data.phase = phase;
    const Field &field = game.getField();
    const Factory &factory = game.getFactory();
    data.width = field.getWidth();
    data.height = field.getHeight();
    data.factory.x = factory.getX();
    data.factory.y = factory.getY();
    data.factory.interval = factory.getInterval();
    data.player = collectRobotData(game.getPlayer());

    for (const Robot &robot : game.getEnemies()) {
        if (robot.isAlive()) {
            data.enemies.push_back(collectRobotData(robot));
        }
    }

    for (int x = 0; x < field.getWidth(); x++) {
        for (int y = 0; y < field.getHeight(); y++) {
            const Cell &cell = field.getCell(x, y);
            if (!cell.getIsPossible())
                data.obstacles.push_back({x, y});
            if (cell.getStatusCount() > 0) {
                CellStatusData cellData{};
                cellData.x = x;
                cellData.y = y;
                for (int i = 0; i < cell.getStatusCount(); i++) {
                    const Status *status = cell.getStatusAt(i);
                    cellData.statuses.push_back({status->getId(), status->getParameters()});
                }
                data.cellStatuses.push_back(cellData);
            }
        }
    }
    return data;
}

template <typename LevelGenerator, int LevelCount>
std::unique_ptr<Game<LevelGenerator, LevelCount>> SaveManager::restoreGame(const SaveData &data)
{
    auto field = restoreField(data);
    if (field == nullptr)
        return nullptr;
    auto player = restoreRobot(data.player);
    if (player == nullptr)
        return nullptr;
    Factory factory{data.factory.interval, data.factory.x, data.factory.y};
    std::deque<Robot> enemies;
    for (const RobotData &enemyData : data.enemies) {
        auto enemy = restoreRobot(enemyData);
        if (enemy == nullptr)
            return nullptr;
        enemies.push_back(std::move(*enemy));
    }
    auto game = std::make_unique<Game<LevelGenerator, LevelCount>>(data.width, data.height);
    game->restoreState(std::move(*field), std::move(*player), factory, std::move(enemies), data.turnNum,
                       data.currentLevel);
    return game;
}