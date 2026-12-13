#pragma once
#include <string>

enum class RenderMode
{
    kStandard,
    kHighlightEnemies,
    kHighlightImpassable,
    kHighlightStatusCells
};

enum class VisualEntity
{
    kPlayer,
    kEnemy,
    kFactory,
    kWall,
    kFloor,
    kSwamp,
    kStatusCell
};

struct CellGlyph
{
    char symbol = '.';
    std::string ansi_color;
};
