#include "KeyBindingsLoader.h"
#include <fstream>
#include <sstream>

Command KeyBindingsLoader::parseCommand(const std::string &name) const
{
    if (name == "MoveUp")
        return Command::MoveUp;
    if (name == "MoveDown")
        return Command::MoveDown;
    if (name == "MoveLeft")
        return Command::MoveLeft;
    if (name == "MoveRight")
        return Command::MoveRight;
    if (name == "UseAbility")
        return Command::UseAbility;
    if (name == "EndTurn")
        return Command::EndTurn;
    if (name == "ExitToMenu")
        return Command::ExitToMenu;
    if (name == "SaveGame")
        return Command::SaveGame;
    if (name == "LoadGame")
        return Command::LoadGame;
    if (name == "Select1")
        return Command::Select1;
    if (name == "Select2")
        return Command::Select2;
    if (name == "Select3")
        return Command::Select3;
    if (name == "Select4")
        return Command::Select4;
    if (name == "Cancel")
        return Command::Cancel;
    if (name == "Confirm")
        return Command::Confirm;

    return Command::Unknown;
}

bool KeyBindingsLoader::parseLine(const std::string &line, KeyBindings &bindings, std::string &error) const
{
    std::string name;
    std::string key;
    std::string extra;
    std::istringstream stream(line);
    if (!(stream >> name >> key) || (stream >> extra)) {
        error = "Некорректный формат строки";
        return false;
    }
    if (key.size() != 1) {
        error = "Некорректная клавиша";
        return false;
    }
    Command command = parseCommand(name);
    if (command == Command::Unknown) {
        error = "Неизвестная команда " + name;
        return false;
    }
    if (bindings.getCommand(key[0]) != Command::Unknown) {
        error = "Эта клавиша уже назначена";
        return false;
    }
    if (bindings.getKey(command) != '\0') {
        error = "Этой команде уже назначена клавиша";
        return false;
    }
    if (!bindings.addBinding(key[0], command)) {
        error = "Некорректное назначение клавиши";
        return false;
    }
    return true;
}


KeyBindings KeyBindingsLoader::load(const std::string &filename, std::string &error) const
{
    error.clear();
    KeyBindings bindings;
    std::ifstream file(filename);
    if (!file.is_open()) {
        error = "Не удается открыть файл конфигурации";
        bindings.setDefaults();
        return bindings;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (!parseLine(line, bindings, error)) {
            bindings.setDefaults();
            return bindings;
        }
    }
    if (!bindings.isValid()) {
        error = "Некорректные настройки управления";
        bindings.setDefaults();
    }
    return bindings;
}