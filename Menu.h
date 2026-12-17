#pragma once
#include "IGameSession.h"
#include "InputHandler.h"
#include "KeyBindings.h"
#include "OutputLines.h"
#include <memory>
#include <string>


class Menu {
private:
    OutputLines outputLines;
    bool customVisual = false;
    std::unique_ptr<IGameSession> restoredSession;
    std::unique_ptr<IGameSession> createSession(const std::string &mode, const KeyBindings &bindings,
                                                InputHandler &inputHandler);
    std::unique_ptr<IGameSession> restoreSession(const SaveData &data, const KeyBindings &bindings,
                                                 InputHandler &inputHandler);
    void runSession(std::unique_ptr<IGameSession> session, bool loaded = false);
    void loadGame(const KeyBindings &bindings, InputHandler &inputHandler);

public:
    void run();
    bool prepareLoad(const SaveData &data, const KeyBindings &bindings, InputHandler &inputHandler);
};