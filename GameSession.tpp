#include "Menu.h"
#include <exception>

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
GameSession<LevelGenerator, LevelCount, VisualStyle>::GameSession(const KeyBindings &bindings,
                                                                  InputHandler &inputHandler,
                                                                  const std::string &mode, Menu &menu)
    : game{std::make_unique<Game<LevelGenerator, LevelCount>>()}, bindings{bindings},
      inputHandler{inputHandler}, exitRequested{false}, mode{mode}, visualMode{1}, menu{menu}
{
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::start(bool loaded)
{
    if (!loaded) {
        game->initializeLevel();
        outputLines.chooseVisual(bindings);
        visualMode = inputHandler.getSelection(inputHandler.readCommand());
        while (visualMode == 0) {
            outputLines.showInvalidChoice();
            outputLines.chooseVisual(bindings);
            visualMode = inputHandler.getSelection(inputHandler.readCommand());
        }
    }
    visual.showStyleError();
    visual.setVisualMode(visualMode);
    play();
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::chooseInitialAbility()
{
    visual.draw(game->getField());
    outputLines.showAbilities(bindings);
    Command command = readCommand();
    if (exitRequested)
        return;

    if (command == Command::SaveGame) {
        saveGame();
        return;
    }
    int abilityId = inputHandler.getSelection(command);
    if (!game->chooseInitialAbility(abilityId)) {
        outputLines.showInvalidChoice();
    }
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::playerStep()
{
    visual.draw(game->getField());
    outputLines.showActions(bindings);
    Command command = readCommand();
    if (exitRequested)
        return;
    switch (command) {
        case Command::MoveUp:
        case Command::MoveDown:
        case Command::MoveLeft:
        case Command::MoveRight:
            if (!game->playerStep(command)) {
                outputLines.showError("Перемещение невозможно");
            }
            break;
        case Command::UseAbility:
            playerAbilityStep();
            break;
        case Command::EndTurn:
            game->playerStep(command);
            break;
        case Command::SaveGame:
            saveGame();
            break;
        default:
            outputLines.showInvalidChoice();
            break;
    }
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::playerAbilityStep()
{
    outputLines.showAbilitiesAfterBegining(game->getPlayerAbilities(), bindings);
    Command command = readCommand();
    if (exitRequested)
        return;
    if (command == Command::SaveGame) {
        saveGame();
        return;
    }
    if (command == Command::Cancel) {
        return;
    }
    int abilityId = inputHandler.getSelection(command);
    if (abilityId == 0) {
        outputLines.showInvalidChoice();
        return;
    }
    int x = 0;
    int y = 0;
    if (abilityId == kLongStrikeId || abilityId == kTeleportationId) {
        outputLines.showCoordinatesRequest();
        Command coordinateCommand;
        if (!inputHandler.readCoordinates(x, y, coordinateCommand)) {
            if (coordinateCommand == Command::SaveGame) {
                saveGame();
            } else if (coordinateCommand == Command::LoadGame) {
                loadGame();
            } else if (coordinateCommand == Command::ExitToMenu) {
                exitRequested = true;
            } else if (coordinateCommand != Command::Cancel) {
                outputLines.showError("Некорректные координаты");
            }
            return;
        }
    }
    int healthBefore = game->getPlayer().getHealth();
    if (!game->playerAbilityStep(abilityId, x, y)) {
        outputLines.showError("Не удалось применить способность");
        return;
    }
    if (abilityId == kHealId) {
        int healthAfter = game->getPlayer().getHealth();
        outputLines.showHealChanged(healthBefore, healthAfter - healthBefore, healthAfter);
    }
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::processRankUps()
{
    auto newAbilities = game->unlockAbility();
    if (!newAbilities.empty()) {
        outputLines.showAbilitiesAfterBegining(newAbilities, bindings);
    } else {
        outputLines.showLineUpdate();
        outputLines.showAbilitiesAfterBegining(game->getPlayerAbilities(), bindings);
    }
    Command command = readCommand();
    if (exitRequested)
        return;
    if (command == Command::SaveGame) {
        saveGame();
        return;
    }
    int abilityId = inputHandler.getSelection(command);
    if (!game->processRankUps(abilityId)) {
        outputLines.showInvalidChoice();
    }
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::play()
{
    while (!exitRequested && game->getPhase() != "FINISHED") {
        int previousLevel = game->getCurrentLevel();

        if (game->advance()) {
            visual.drawInfo(game->getPlayer());
            if (previousLevel != game->getCurrentLevel()) {
                outputLines.showNextLevel(game->getCurrentLevel());
            }
            continue;
        }

        const std::string &phase = game->getPhase();
        if (phase == "INITIAL_ABILITY") {
            chooseInitialAbility();
        } else if (phase == "PLAYER") {
            playerStep();
        } else if (phase == "RANK_UP") {
            processRankUps();
        }
    }
    if (exitRequested)
        return;
    visual.draw(game->getField());
    outputLines.showGameResult(game->isVictory());
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
const std::string &GameSession<LevelGenerator, LevelCount, VisualStyle>::getMode() const
{
    return mode;
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
void GameSession<LevelGenerator, LevelCount, VisualStyle>::saveGame()
{
    SaveData data = saveManager.collectData(*game, visualMode, game->getPhase(), getMode());
    if (!saveManager.save("save.txt", data)) {
        outputLines.showError("Не удалось сохранить игру");
        return;
    }
    outputLines.showSaveSuccess();
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
bool GameSession<LevelGenerator, LevelCount, VisualStyle>::restore(const SaveData &data)
{
    if (data.mode != mode)
        return false;
    auto restoredGame = saveManager.restoreGame<LevelGenerator, LevelCount>(data);
    if (restoredGame == nullptr)
        return false;
    if (!restoredGame->restorePhase(data.phase))
        return false;
    game = std::move(restoredGame);
    visualMode = data.visualMode;
    exitRequested = false;
    visual.setVisualMode(visualMode);
    return true;
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
bool GameSession<LevelGenerator, LevelCount, VisualStyle>::loadGame()
{
    SaveData data{};
    try {
        if (!saveManager.load("save.txt", data)) {
            outputLines.showError("Не удалось загрузить игру");
            return false;
        }
        if (!menu.prepareLoad(data, bindings, inputHandler)) {
            outputLines.showError("Не удалось восстановить игру");
            return false;
        }
    } catch (const std::exception &error) {
        outputLines.showError(error.what());
        return false;
    }
    exitRequested = true;
    return true;
}

template <typename LevelGenerator, int LevelCount, typename VisualStyle>
Command GameSession<LevelGenerator, LevelCount, VisualStyle>::readCommand()
{
    Command command = inputHandler.readCommand();
    while (command == Command::LoadGame && !loadGame()) {
        command = inputHandler.readCommand();
    }
    if (command == Command::ExitToMenu)
        exitRequested = true;
    return command;
}
