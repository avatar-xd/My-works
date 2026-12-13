#pragma once
#include "render_types.h"

class StandardRenderStrategy
{
public:
    StandardRenderStrategy() = default;
    CellGlyph GetGlyph(VisualEntity entity, RenderMode mode, char base_terrain) const;
};
