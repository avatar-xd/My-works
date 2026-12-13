#include "fixed_levels_strategy.h"
#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "ability_factory.h"

FixedLevelsStrategy::FixedLevelsStrategy(std::vector<std::string> level_files)
    : level_files_(std::move(level_files))
{
    if (level_files_.empty())
    {
        throw std::invalid_argument("FixedLevelsStrategy requires at least one level file!");
    }
}

int FixedLevelsStrategy::GetTotalLevels() const
{
    return static_cast<int>(level_files_.size());
}

bool FixedLevelsStrategy::HasNextLevel(int current_level) const
{
    return current_level >= 1 && current_level < GetTotalLevels();
}

std::string FixedLevelsStrategy::GetModeName() const
{
    return "Fixed Levels (" + std::to_string(GetTotalLevels()) + ")";
}

GameEngine FixedLevelsStrategy::CreateFirstLevel(AbilityType initial_ability,
                                                 const DifficultySettings &difficulty,
                                                 ILogger *logger) const
{
    Robot player_robot(false);
    AbilityFactory factory;
    player_robot.AddAbility(factory.CreateAbility(initial_ability));
    return LoadLevelFromFile(level_files_[0], 1, std::move(player_robot), difficulty, logger);
}

GameEngine FixedLevelsStrategy::CreateNextLevel(int next_level,
                                                Robot &&existing_player,
                                                const DifficultySettings &difficulty,
                                                ILogger *logger) const
{
    if (next_level < 1 || next_level > GetTotalLevels())
    {
        throw std::out_of_range("Requested fixed level index is out of range!");
    }
    bool keep_statuses = difficulty.HasModifier(GameModifier::kKeepStatusesBetweenLevels);
    existing_player.PrepareForNextLevel(keep_statuses);
    return LoadLevelFromFile(level_files_[static_cast<size_t>(next_level - 1)],
                             next_level,
                             std::move(existing_player),
                             difficulty,
                             logger);
}

GameEngine FixedLevelsStrategy::LoadLevelFromFile(const std::string &file_path,
                                                  int level_number,
                                                  Robot &&player_robot,
                                                  const DifficultySettings &difficulty,
                                                  ILogger *logger) const
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open fixed level file: " + file_path);
    }

    int height = 0;
    int width = 0;
    if (!(file >> height >> width))
    {
        throw std::runtime_error("Invalid map dimensions header in " + file_path);
    }

    MapData map(height, width);
    int player_x = width / 2;
    int player_y = height / 2;
    bool has_player = false;
    std::vector<RobotActor> enemies;
    std::vector<RobotFactory> factories;
    AbilityFactory ability_factory;
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> status_dist(0, 4);

    std::string token;
    while (file >> token)
    {
        if (token[0] == '#')
        {
            std::string rest;
            std::getline(file, rest);
            continue;
        }
        if (token == "PLAYER")
        {
            if (!(file >> player_x >> player_y) || !map.IsInBounds(player_x, player_y))
            {
                throw std::runtime_error("Invalid PLAYER coordinates in " + file_path);
            }
            has_player = true;
        }
        else if (token == "FACTORY")
        {
            int fx = 0;
            int fy = 0;
            int interval = RobotFactory::kDefaultSpawnInterval;
            if (!(file >> fx >> fy >> interval))
            {
                throw std::runtime_error("Invalid FACTORY definition in " + file_path);
            }
            if (!map.IsInBounds(fx, fy) ||
                !map.IsInBounds(fx + RobotFactory::kFactorySize - 1,
                                fy + RobotFactory::kFactorySize - 1))
            {
                throw std::runtime_error("FACTORY out of map bounds in " + file_path);
            }
            for (int dy = fy; dy < fy + RobotFactory::kFactorySize; ++dy)
            {
                for (int dx = fx; dx < fx + RobotFactory::kFactorySize; ++dx)
                {
                    map.SetCellPassable(dx, dy, false);
                }
            }
            factories.emplace_back(fx, fy, interval);
        }
        else if (token == "ENEMY")
        {
            int ex = 0;
            int ey = 0;
            int rank = 1;
            std::string ability_name;
            if (!(file >> ex >> ey >> rank >> ability_name) || !map.IsInBounds(ex, ey))
            {
                throw std::runtime_error("Invalid ENEMY definition in " + file_path);
            }
            Robot enemy(true);
            AbilityType ab_type = (ability_name == "TELEPORT")
                                      ? AbilityType::kTeleport
                                      : AbilityType::kHeal;
            enemy.AddAbility(ability_factory.CreateAbility(ab_type));
            enemy.ApplyEnemyScaling(rank + difficulty.GetExtraEnemyRank(),
                                    difficulty.GetEnemyStatMultiplier());
            enemies.push_back(RobotActor{std::move(enemy), ex, ey});
        }
        else if (token == "GRID")
        {
            for (int y = 0; y < height; ++y)
            {
                std::string row;
                if (!(file >> row) || static_cast<int>(row.size()) != width)
                {
                    throw std::runtime_error("Invalid GRID row in " + file_path);
                }
                for (int x = 0; x < width; ++x)
                {
                    char ch = row[static_cast<size_t>(x)];
                    if (ch == '#')
                    {
                        map.SetCellPassable(x, y, false);
                    }
                    else if (ch == '~')
                    {
                        map.SetCellPassable(x, y, true);
                        map.SetCellCost(x, y, 2);
                    }
                    else if (ch == 'S')
                    {
                        map.SetCellPassable(x, y, true);
                        int roll = status_dist(rng);
                        StatusType st = (roll == 4)
                                            ? StatusType::kItemDrop
                                            : static_cast<StatusType>(roll);
                        map.GetCell(x, y).AddStatus(st);
                    }
                    else if (ch == '.')
                    {
                        map.SetCellPassable(x, y, true);
                    }
                    else
                    {
                        throw std::runtime_error("Unknown cell symbol in " + file_path);
                    }
                }
            }
        }
        else
        {
            throw std::runtime_error("Unknown token '" + token + "' in " + file_path);
        }
    }

    if (!has_player || !map.IsCellPassable(player_x, player_y))
    {
        throw std::runtime_error("Player position missing or impassable in " + file_path);
    }

    RobotActor player_actor{std::move(player_robot), player_x, player_y};
    return GameEngine(std::move(map),
                      std::move(player_actor),
                      std::move(enemies),
                      std::move(factories),
                      level_number,
                      difficulty,
                      logger);
}
