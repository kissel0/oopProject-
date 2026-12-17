#include "FileStyle.h"
#include <fstream>

FileStyle::FileStyle() : styles{}, error{}
{
    if (!load(kVisualFile)) {
        setDefaults();
        error = "Некорректный файл визуализации. "
                "Используются стандартные настройки.";
    }
}

bool FileStyle::load(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;
    std::string label, symbol;
    int mode, color;
    for (int i = 0; i < kVisualModeCount; i++) {
        if (!(file >> label >> mode))
            return false;
        if (label != "MODE" || mode != i + 1)
            return false;
        for (int j = 0; j < kVisualEntityCount; j++) {
            if (!(file >> symbol >> color))
                return false;
            if (symbol == "space")
                symbol = " ";
            if (symbol.size() != 1)
                return false;
            if (symbol[0] < ' ' || symbol[0] > '~')
                return false;
            if (color != 0 && !(color >= 30 && color <= 37) && !(color >= 40 && color <= 47))
                return false;
            styles[i][j] = {symbol[0], std::to_string(color)};
        }
    }
    std::string extra;
    if (file >> extra)
        return false;
    return true;
}

void FileStyle::setDefaults()
{
    StandardStyle standardStyle;
    Entity entities[kVisualEntityCount] = {Entity::Player,      Entity::Enemy, Entity::Obstacle,
                                           Entity::FactoryCell, Entity::Empty, Entity::SingleStatus,
                                           Entity::DoubleStatus};
    for (int i = 0; i < kVisualModeCount; i++) {
        for (int j = 0; j < kVisualEntityCount; j++) {
            styles[i][j] = standardStyle.getStyle(i + 1, entities[j]);
        }
    }
}

CellStyle FileStyle::getStyle(int mode, Entity entity) const
{
    return styles[mode - 1][entity];
}

const std::string &FileStyle::getError() const
{
    return error;
}