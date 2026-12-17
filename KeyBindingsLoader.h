#pragma once
#include "KeyBindings.h"
#include <string>


class KeyBindingsLoader {
private:
    Command parseCommand(const std::string &name) const;
    bool parseLine(const std::string &line, KeyBindings &bindings, std::string &error) const;

public:
    KeyBindings load(const std::string &file, std::string &error) const;
};