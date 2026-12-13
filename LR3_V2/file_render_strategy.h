#pragma once
#include <map>
#include <string>
#include <utility>
#include "render_types.h"
#include "standard_render_strategy.h"

class FileRenderStrategy
{
public:
    explicit FileRenderStrategy(const std::string &config_path = "visual_config.cfg");
    CellGlyph GetGlyph(VisualEntity entity, RenderMode mode, char base_terrain) const;

private:
    std::map<std::pair<RenderMode, VisualEntity>, CellGlyph> custom_glyphs_;
    StandardRenderStrategy fallback_;

    void LoadFromFile(const std::string &config_path);
    bool ParseMode(const std::string &token, RenderMode &out_mode) const;
    bool ParseEntity(const std::string &token, VisualEntity &out_entity) const;
    std::string ColorNameToAnsi(const std::string &color_name) const;
};
