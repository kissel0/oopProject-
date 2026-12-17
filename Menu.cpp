#include "Menu.h"
#include "Command.h"
#include "Constants.h"
#include "FixedLevel.h"
#include "GameSession.h"
#include "InputHandler.h"
#include "KeyBindings.h"
#include "KeyBindingsLoader.h"
#include "RandomLevel.h"
#include "SaveManager.h"
#include <exception>
#include <string>
#include <utility>


void Menu::run()
{
    KeyBindingsLoader loader;
    std::string error;
    KeyBindings bindings = loader.load(kKeyBindingsFile, error);
    InputHandler inputHandler(bindings);
    if (!error.empty()) {
        outputLines.showError(error + ". Используются настройки управления по умолчанию.");
    }
    outputLines.chooseVisualStyle(bindings);
    int styleChoice = inputHandler.getSelection(inputHandler.readCommand());
    while (styleChoice != 1 && styleChoice != 2) {
        outputLines.showInvalidChoice();
        outputLines.chooseVisualStyle(bindings);
        styleChoice = inputHandler.getSelection(inputHandler.readCommand());
    }
    customVisual = (styleChoice == 2);
    outputLines.showMenu(bindings);
    Command choice = inputHandler.readCommand();
    while (choice != Command::Cancel) {
        try {
            switch (choice) {
                case Command::Select1:
                    runSession(createSession("RANDOM", bindings, inputHandler));
                    break;
                case Command::Select2:
                    runSession(createSession("ENDLESS", bindings, inputHandler));
                    break;
                case Command::Select3:
                    runSession(createSession("FIXED", bindings, inputHandler));
                    break;
                case Command::Select4:
                    loadGame(bindings, inputHandler);
                    break;
                default:
                    break;
            }
        } catch (const std::exception &error) {
            outputLines.showError(error.what());
        }
        outputLines.showMenu(bindings);
        choice = inputHandler.readCommand();
    }
}

void Menu::loadGame(const KeyBindings &bindings, InputHandler &inputHandler)
{
    SaveManager saveManager;
    SaveData data{};
    if (!saveManager.load("save.txt", data)) {
        outputLines.showError("Не удалось загрузить игру");
        return;
    }
    auto session = restoreSession(data, bindings, inputHandler);
    if (session == nullptr) {
        outputLines.showError("Не удалось восстановить игру");
        return;
    }
    runSession(std::move(session), true);
}

std::unique_ptr<IGameSession> Menu::createSession(const std::string &mode, const KeyBindings &bindings,
                                                  InputHandler &inputHandler)
{
    if (mode == "RANDOM") {
        if (customVisual) {
            return std::make_unique<GameSession<RandomLevel, kLevelCount, FileStyle> >(bindings, inputHandler,
                                                                                       mode, *this);
        }
        return std::make_unique<GameSession<RandomLevel, kLevelCount, StandardStyle> >(bindings, inputHandler,
                                                                                       mode, *this);
    }

    if (mode == "ENDLESS") {
        if (customVisual) {
            return std::make_unique<GameSession<RandomLevel, 0, FileStyle> >(bindings, inputHandler, mode,
                                                                             *this);
        }
        return std::make_unique<GameSession<RandomLevel, 0, StandardStyle> >(bindings, inputHandler, mode,
                                                                             *this);
    }

    if (mode == "FIXED") {
        if (customVisual) {
            return std::make_unique<GameSession<FixedLevel, kFixedLevelCount, FileStyle> >(
                bindings, inputHandler, mode, *this);
        }

        return std::make_unique<GameSession<FixedLevel, kFixedLevelCount, StandardStyle> >(
            bindings, inputHandler, mode, *this);
    }
    return nullptr;
}

std::unique_ptr<IGameSession> Menu::restoreSession(const SaveData &data, const KeyBindings &bindings,
                                                   InputHandler &inputHandler)
{
    auto session = createSession(data.mode, bindings, inputHandler);
    if (session == nullptr)
        return nullptr;
    if (!session->restore(data))
        return nullptr;
    return session;
}

bool Menu::prepareLoad(const SaveData &data, const KeyBindings &bindings, InputHandler &inputHandler)
{
    restoredSession = restoreSession(data, bindings, inputHandler);
    if (restoredSession == nullptr)
        return false;
    return true;
}

void Menu::runSession(std::unique_ptr<IGameSession> session, bool loaded)
{
    restoredSession.reset();
    while (session != nullptr) {
        session->start(loaded);
        if (restoredSession == nullptr)
            break;
        session = std::move(restoredSession);
        loaded = true;
    }
}