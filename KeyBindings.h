#pragma once
#include "Command.h"
#include <map>

class KeyBindings {
private:
    std::map<char, Command> bindings;

public:
    Command getCommand(char key) const;
    char getKey(Command command) const;
    bool isValid() const;
    void setDefaults();
    bool addBinding(char key, Command command);
};