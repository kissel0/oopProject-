#pragma once
#include "CellStyle.h"
#include "Entity.h"
#include <string>

class StandardStyle {
private:
    std::string error;

public:
    CellStyle getStyle(int mode, Entity entity) const;
    const std::string &getError() const;
};