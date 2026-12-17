#pragma once
#include "CellStyle.h"
#include "Entity.h"

class Field;
class Cell;
class Robot;
template <typename Style> class Visual {
private:
    int visualMode;
    Style style;
    Entity getEntity(const Cell &cell) const;
    void drawCell(const Cell &cell) const;

public:
    Visual();
    void setVisualMode(int mode);
    void showStyleError() const;
    void drawInfo(const Robot &robot);
    void draw(const Field &field);
};
#include "Visual.tpp"