#pragma once
#include "Constants.h"
#include "StandartStyle.h"
#include <string>

class FileStyle {
private:
    CellStyle styles[kVisualModeCount][kVisualEntityCount];
    std::string error;
    bool load(const std::string &filename);
    void setDefaults();

public:
    FileStyle();
    CellStyle getStyle(int mode, Entity entity) const;
    const std::string &getError() const;
};