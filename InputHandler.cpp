#include "InputHandler.h"
#include <iostream>
#include <sstream>
#include <string>

InputHandler::InputHandler(const KeyBindings &bindings) : bindings{bindings} {}

Command InputHandler::readCommand()
{
    char key;

    if (!(std::cin >> key)) {
        std::cin.clear();
        return Command::Unknown;
    }

    std::string line;
    std::getline(std::cin, line);

    return bindings.getCommand(key);
}

char InputHandler::getKey(Command command) const
{
    return bindings.getKey(command);
}

int InputHandler::getSelection(Command command) const
{
    switch (command) {
        case Command::Select1:
            return 1;
        case Command::Select2:
            return 2;
        case Command::Select3:
            return 3;
        case Command::Select4:
            return 4;
        default:
            return 0;
    }
}

bool InputHandler::readCoordinates(int &x, int &y, Command &command)
{
    command = Command::Unknown;
    std::string line;
    if (!std::getline(std::cin, line))
        return false;
    std::istringstream input(line);
    char extra;
    if ((input >> x >> y) && !(input >> extra))
        return true;
    std::istringstream keyInput(line);
    char key;
    if ((keyInput >> key) && !(keyInput >> extra)) {
        command = bindings.getCommand(key);
    }
    return false;
}