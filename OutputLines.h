#pragma once
#include "KeyBindings.h"
#include <string>
#include <vector>


class OutputLines {
public:
    void showActions(const KeyBindings &bindings);
    void showAbilities(const KeyBindings &bindings);
    void showAbilitiesAfterBegining(const std::vector<std::pair<int, std::string>> &abilities,
                                    const KeyBindings &bindings);
    void showNotEnoughEnergy();
    void showCoordinatesRequest();
    void showInvalidChoice();
    void showHealChanged(int healthBefor, int healthUp, int healthAfter);
    void showLineUpdate();
    void chooseVisual(const KeyBindings &bindings);
    void showNextLevel(int level);
    void showMenu(const KeyBindings &bindings);
    void showGameResult(bool result);
    void showError(const std::string &message);
    void showSaveSuccess();
    void chooseVisualStyle(const KeyBindings &bindings);
};