#include "file_render_strategy.h"
#include <fstream>
#include <iostream>
#include <sstream>

FileRenderStrategy::FileRenderStrategy(const std::string &config_path)
{
    LoadFromFile(config_path);
}

void FileRenderStrategy::LoadFromFile(const std::string &config_path)
{
    std::ifstream file(config_path);
    if (!file.is_open())
    {
        std::cout << "Note: '" << config_path
                  << "' not found, using fallback visual defaults.\n";
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }
        std::istringstream iss(line);
        std::string mode_str;
        std::string entity_str;
        std::string symbol_str;
        std::string color_str;

        if (!(iss >> mode_str >> entity_str >> symbol_str >> color_str))
        {
            continue;
        }
        if (symbol_str.size() != 1)
        {
            continue;
        }

        RenderMode mode = RenderMode::kStandard;
        VisualEntity entity = VisualEntity::kFloor;
        if (!ParseMode(mode_str, mode) || !ParseEntity(entity_str, entity))
        {
            continue;
        }

        custom_glyphs_[{mode, entity}] = {symbol_str[0], ColorNameToAnsi(color_str)};
    }
}

bool FileRenderStrategy::ParseMode(const std::string &token, RenderMode &out_mode) const
{
    if (token == "STANDARD")
        out_mode = RenderMode::kStandard;
    else if (token == "HIGHLIGHT_ENEMIES")
        out_mode = RenderMode::kHighlightEnemies;
    else if (token == "HIGHLIGHT_IMPASSABLE")
        out_mode = RenderMode::kHighlightImpassable;
    else if (token == "HIGHLIGHT_STATUS")
        out_mode = RenderMode::kHighlightStatusCells;
    else
        return false;
    return true;
}

bool FileRenderStrategy::ParseEntity(const std::string &token, VisualEntity &out_entity) const
{
    if (token == "PLAYER")
        out_entity = VisualEntity::kPlayer;
    else if (token == "ENEMY")
        out_entity = VisualEntity::kEnemy;
    else if (token == "FACTORY")
        out_entity = VisualEntity::kFactory;
    else if (token == "WALL")
        out_entity = VisualEntity::kWall;
    else if (token == "FLOOR")
        out_entity = VisualEntity::kFloor;
    else if (token == "SWAMP")
        out_entity = VisualEntity::kSwamp;
    else if (token == "STATUS_CELL")
        out_entity = VisualEntity::kStatusCell;
    else
        return false;
    return true;
}

std::string FileRenderStrategy::ColorNameToAnsi(const std::string &color_name) const
{
    if (color_name == "RED")
        return "\033[1;31m";
    if (color_name == "GREEN")
        return "\033[1;32m";
    if (color_name == "YELLOW")
        return "\033[1;33m";
    if (color_name == "BLUE")
        return "\033[1;34m";
    if (color_name == "MAGENTA")
        return "\033[1;35m";
    if (color_name == "CYAN")
        return "\033[1;36m";
    if (color_name == "WHITE")
        return "\033[1;37m";
    return "";
}

CellGlyph FileRenderStrategy::GetGlyph(VisualEntity entity,
                                       RenderMode mode,
                                       char base_terrain) const
{
    auto exact_it = custom_glyphs_.find({mode, entity});
    if (exact_it != custom_glyphs_.end())
    {
        return exact_it->second;
    }
    auto std_it = custom_glyphs_.find({RenderMode::kStandard, entity});
    if (std_it != custom_glyphs_.end() && mode == RenderMode::kStandard)
    {
        return std_it->second;
    }
    return fallback_.GetGlyph(entity, mode, base_terrain);
}
