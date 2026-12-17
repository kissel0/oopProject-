#pragma once
#include "FileStyle.h"
#include "Game.h"
#include "IGameSession.h"
#include "InputHandler.h"
#include "KeyBindings.h"
#include "OutputLines.h"
#include "SaveManager.h"
#include "StandartStyle.h"
#include "Visual.h"
#include <memory>
#include <string>
#include <utility>


class Menu;
template <typename LevelGenerator, int LevelCount, typename VisualStyle>
class GameSession : public IGameSession {
private:
    std::unique_ptr<Game<LevelGenerator, LevelCount>> game;
    const KeyBindings &bindings;
    InputHandler &inputHandler;
    bool exitRequested;
    OutputLines outputLines;
    Visual<VisualStyle> visual;
    std::string mode;
    int visualMode;
    Menu &menu;
    SaveManager saveManager;
    bool loadGame();
    Command readCommand();
    void chooseInitialAbility();
    void playerStep();
    void playerAbilityStep();
    void processRankUps();
    void play();
    void saveGame();

public:
    GameSession(const KeyBindings &bindings, InputHandler &inputHandler, const std::string &mode, Menu &menu);

    void start(bool loaded = false) override;
    const std::string &getMode() const;
    bool restore(const SaveData &data) override;
};

#include "GameSession.tpp"
