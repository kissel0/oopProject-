#pragma once
#include "KeyBindings.h"


class InputHandler {
private:
    KeyBindings bindings;

public:
    InputHandler(const KeyBindings &bindings);
    Command readCommand();
    char getKey(Command command) const;
    int getSelection(Command command) const;
    bool readCoordinates(int &x, int &y, Command &command);
};