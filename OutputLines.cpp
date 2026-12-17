#include "OutputLines.h"
#include "Constants.h"
#include "KeyBindings.h"
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

void OutputLines::showActions(const KeyBindings &bindings)
{
    std::cout << bindings.getKey(Command::MoveUp) << " - Движение вверх\n";

    std::cout << bindings.getKey(Command::MoveDown) << " - Движение вниз\n";

    std::cout << bindings.getKey(Command::MoveLeft) << " - Движение влево\n";

    std::cout << bindings.getKey(Command::MoveRight) << " - Движение вправо\n";

    std::cout << bindings.getKey(Command::UseAbility) << " - Использовать способность\n";

    std::cout << bindings.getKey(Command::EndTurn) << " - Завершить ход\n";

    std::cout << bindings.getKey(Command::SaveGame) << " - Сохранить игру\n";

    std::cout << bindings.getKey(Command::LoadGame) << " - Загрузить игру\n";

    std::cout << bindings.getKey(Command::ExitToMenu) << " - Выйти в меню\n";
}


void OutputLines::showAbilities(const KeyBindings &bindings)
{
    std::cout << "Выберите начальную способность:\n";
    std::cout << bindings.getKey(Command::Select1) << " - Удар вокруг\n";

    std::cout << bindings.getKey(Command::Select2) << " - Дальний удар\n";

    std::cout << bindings.getKey(Command::Select3) << " - Лечение\n";

    std::cout << bindings.getKey(Command::Select4) << " - Телепортация\n";
}

void OutputLines::chooseVisual(const KeyBindings &bindings)
{
    std::cout << "Выберите режим визуализации:\n";

    std::cout << bindings.getKey(Command::Select1) << " - Стандартный режим\n";

    std::cout << bindings.getKey(Command::Select2) << " - Подсветка врагов\n";

    std::cout << bindings.getKey(Command::Select3) << " - Подсветка препятствий\n";

    std::cout << bindings.getKey(Command::Select4) << " - Подсветка клеток со статусами\n";
}

void OutputLines::showAbilitiesAfterBegining(const std::vector<std::pair<int, std::string>> &abilities,
                                             const KeyBindings &bindings)
{
    for (const auto &ability : abilities) {
        Command command = Command::Unknown;
        switch (ability.first) {
            case kAroundStrikeId:
                command = Command::Select1;
                break;
            case kLongStrikeId:
                command = Command::Select2;
                break;
            case kHealId:
                command = Command::Select3;
                break;
            case kTeleportationId:
                command = Command::Select4;
                break;
        }
        std::cout << bindings.getKey(command) << " - " << ability.second << "\n";
    }
}

void OutputLines::showNotEnoughEnergy()
{
    std::cout << "Недостаточно энергии для способности\n";
}

void OutputLines::showCoordinatesRequest()
{
    std::cout << "Введите координаты цели (x, y): ";
}

void OutputLines::showInvalidChoice()
{
    std::cout << "Такого пункта нет, выберите из списка\n";
}

void OutputLines::showHealChanged(int healthBefor, int healthUp, int healthAfter)
{
    std::cout << "Здоровье до лечения: " << healthBefor << '\n';
    std::cout << "Лечение: " << healthUp << '\n';
    std::cout << "Здоровье после лечения: " << healthAfter << '\n';
}

void OutputLines::showLineUpdate()
{
    std::cout << "Способности закончились. Выбирите номер той, которую хотите улучшить:";
}

void OutputLines::showNextLevel(int level)
{
    std::cout << "\nПредыдущий уровень пройден!\n";
    std::cout << "Уровень " << level << " \n\n";
}

void OutputLines::showMenu(const KeyBindings &bindings)
{
    std::cout << "\n    Главное меню\n";
    std::cout << bindings.getKey(Command::Select1) << " - Случайные уровни\n";
    std::cout << bindings.getKey(Command::Select2) << " - Бесконечный режим\n";
    std::cout << bindings.getKey(Command::Select3) << " - Фиксированные уровни\n";
    std::cout << bindings.getKey(Command::Select4) << " - Загрузить игру\n";
    std::cout << bindings.getKey(Command::Cancel) << " - Выход\n";
}


void OutputLines::showError(const std::string &message)
{
    std::cerr << message << "\n";
}

void OutputLines::showGameResult(bool result)
{
    if (result) {
        std::cout << "Вы победили!\n";
    } else {
        std::cout << "Вы проиграли!\n";
    }
}

void OutputLines::showSaveSuccess()
{
    std::cout << "Игра успешно сохранена\n";
}

void OutputLines::chooseVisualStyle(const KeyBindings &bindings)
{
    std::cout << "Выберите тип визуализации:\n";
    std::cout << bindings.getKey(Command::Select1) << " - Стандартная визуализация\n";
    std::cout << bindings.getKey(Command::Select2) << " - Пользовательская визуализация\n";
}