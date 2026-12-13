#include "standard_render_strategy.h"

namespace
{
    constexpr const char *kColorRed = "\033[1;31m";
    constexpr const char *kColorGreen = "\033[1;32m";
    constexpr const char *kColorYellow = "\033[1;33m";
    constexpr const char *kColorCyan = "\033[1;36m";
}

CellGlyph StandardRenderStrategy::GetGlyph(VisualEntity entity,
                                           RenderMode mode,
                                           char base_terrain) const
{
    switch (entity)
    {
    case VisualEntity::kPlayer:
        return {'P', kColorGreen};
    case VisualEntity::kFactory:
        return {'F', (mode == RenderMode::kHighlightImpassable) ? kColorCyan : ""};
    case VisualEntity::kWall:
        return {'#', (mode == RenderMode::kHighlightImpassable) ? kColorCyan : ""};
    case VisualEntity::kEnemy:
        return {'E', (mode == RenderMode::kHighlightEnemies) ? kColorRed : ""};
    case VisualEntity::kStatusCell:
        return {base_terrain, (mode == RenderMode::kHighlightStatusCells) ? kColorYellow : ""};
    case VisualEntity::kSwamp:
        return {'~', ""};
    case VisualEntity::kFloor:
    default:
        return {'.', ""};
    }
}
