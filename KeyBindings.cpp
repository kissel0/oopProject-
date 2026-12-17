#include "KeyBindings.h"
#include "Constants.h"

bool KeyBindings::addBinding(char key, Command command)
{
    if (command == Command::Unknown)
        return false;
    for (const auto &binding : bindings) {
        if (binding.first == key || binding.second == command)
            return false;
    }
    bindings[key] = command;
    return true;
}

void KeyBindings::setDefaults()
{
    bindings.clear();
    addBinding('w', Command::MoveUp);
    addBinding('s', Command::MoveDown);
    addBinding('a', Command::MoveLeft);
    addBinding('d', Command::MoveRight);
    addBinding('e', Command::UseAbility);
    addBinding('t', Command::EndTurn);
    addBinding('m', Command::ExitToMenu);
    addBinding('f', Command::SaveGame);
    addBinding('l', Command::LoadGame);
    addBinding('1', Command::Select1);
    addBinding('2', Command::Select2);
    addBinding('3', Command::Select3);
    addBinding('4', Command::Select4);
    addBinding('0', Command::Cancel);
    addBinding('r', Command::Confirm);
}

Command KeyBindings::getCommand(char key) const
{
    auto it = bindings.find(key);
    if (it != bindings.end()) {
        return it->second;
    }
    return Command::Unknown;
}

char KeyBindings::getKey(Command command) const
{
    for (const auto &binding : bindings) {
        if (command == binding.second)
            return binding.first;
    }
    return '\0';
}

bool KeyBindings::isValid() const
{
    return bindings.size() == kCommandCount;
}