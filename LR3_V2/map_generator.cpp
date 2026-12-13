#include "map_generator.h"
#include <algorithm>
#include <utility>
#include "ability_factory.h"

MapGenerator::MapGenerator() : rng_(std::random_device{}()) {}

GameEngine MapGenerator::CreateDefaultLevel(int height,
                                            int width,
                                            AbilityType initial_player_ability)
{
    MapData map(height, width);
    GenerateTerrain(map, 1);

    RobotActor player = SpawnPlayer(map, initial_player_ability);
    std::vector<RobotActor> enemies =
        SpawnEnemies(map, player, kDefaultEnemiesCount, 1, 1.0);
    std::vector<RobotFactory> factories =
        SpawnFactories(map, player, enemies, kDefaultFactoriesCount);

    return GameEngine(std::move(map),
                      std::move(player),
                      std::move(enemies),
                      std::move(factories),
                      1);
}

GameEngine MapGenerator::CreateScaledLevel(int level_number,
                                           AbilityType initial_player_ability,
                                           const DifficultySettings &difficulty,
                                           ILogger *logger)
{
    MapData map(kDefaultMapHeight, kDefaultMapWidth);
    GenerateTerrain(map, level_number);

    RobotActor player = SpawnPlayer(map, initial_player_ability);
    int enemy_count = kDefaultEnemiesCount + std::max(0, level_number - 1);
    int enemy_rank = 1 + std::max(0, level_number - 1) + difficulty.GetExtraEnemyRank();
    std::vector<RobotActor> enemies = SpawnEnemies(
        map, player, enemy_count, enemy_rank, difficulty.GetEnemyStatMultiplier());

    int factory_count = kDefaultFactoriesCount + (level_number >= 3 ? 1 : 0);
    std::vector<RobotFactory> factories =
        SpawnFactories(map, player, enemies, factory_count);

    return GameEngine(std::move(map),
                      std::move(player),
                      std::move(enemies),
                      std::move(factories),
                      level_number,
                      difficulty,
                      logger);
}

GameEngine MapGenerator::BuildLevelWithExistingPlayer(int level_number,
                                                      Robot &&existing_player,
                                                      const DifficultySettings &difficulty,
                                                      ILogger *logger)
{
    MapData map(kDefaultMapHeight, kDefaultMapWidth);
    GenerateTerrain(map, level_number);

    bool keep_statuses = difficulty.HasModifier(GameModifier::kKeepStatusesBetweenLevels);
    existing_player.PrepareForNextLevel(keep_statuses);
    RobotActor player{std::move(existing_player), map.GetWidth() / 2, map.GetHeight() / 2};

    int enemy_count = kDefaultEnemiesCount + std::max(0, level_number - 1);
    int enemy_rank = 1 + std::max(0, level_number - 1) + difficulty.GetExtraEnemyRank();
    std::vector<RobotActor> enemies = SpawnEnemies(
        map, player, enemy_count, enemy_rank, difficulty.GetEnemyStatMultiplier());

    int factory_count = kDefaultFactoriesCount + (level_number >= 3 ? 1 : 0);
    std::vector<RobotFactory> factories =
        SpawnFactories(map, player, enemies, factory_count);

    return GameEngine(std::move(map),
                      std::move(player),
                      std::move(enemies),
                      std::move(factories),
                      level_number,
                      difficulty,
                      logger);
}

void MapGenerator::GenerateTerrain(MapData &map, int level_number)
{
    std::uniform_int_distribution<int> terrain_dist(0, 99);
    std::uniform_int_distribution<int> status_count_dist(0, 99);
    std::uniform_int_distribution<int> status_type_dist(0, 4);

    int center_x = map.GetWidth() / 2;
    int center_y = map.GetHeight() / 2;
    int level_status_bonus = std::min(30, std::max(0, level_number - 1) * 6);

    for (int y = 1; y < map.GetHeight() - 1; ++y)
    {
        for (int x = 1; x < map.GetWidth() - 1; ++x)
        {
            if (x == center_x && y == center_y)
            {
                continue;
            }

            int roll = terrain_dist(rng_);
            if (roll < 25)
            {
                map.SetCellCost(x, y, kDifficultTerrainCost);
            }

            int status_roll = status_count_dist(rng_) + level_status_bonus;
            int statuses_to_add = 0;
            if (status_roll >= 85)
            {
                statuses_to_add = 2;
            }
            else if (status_roll >= 70)
            {
                statuses_to_add = 1;
            }

            Cell &cell = map.GetCell(x, y);
            for (int s = 0; s < statuses_to_add; ++s)
            {
                int type_roll = status_type_dist(rng_);
                StatusType chosen = (type_roll == 4)
                                        ? StatusType::kItemDrop
                                        : static_cast<StatusType>(type_roll);
                cell.AddStatus(chosen);
            }
        }
    }
}

RobotActor MapGenerator::SpawnPlayer(const MapData &map, AbilityType initial_ability) const
{
    Robot player_robot(false);
    AbilityFactory ability_factory;
    player_robot.AddAbility(ability_factory.CreateAbility(initial_ability));
    return RobotActor{std::move(player_robot), map.GetWidth() / 2, map.GetHeight() / 2};
}

std::vector<RobotActor> MapGenerator::SpawnEnemies(
    const MapData &map,
    const RobotActor &player,
    int count,
    int target_rank,
    double stat_multiplier)
{
    std::vector<RobotActor> enemies;
    std::uniform_int_distribution<int> dist_x(1, map.GetWidth() - 2);
    std::uniform_int_distribution<int> dist_y(1, map.GetHeight() - 2);
    std::uniform_int_distribution<int> ability_dist(0, 1);
    AbilityFactory ability_factory;

    for (int i = 0; i < count; ++i)
    {
        int x = 0;
        int y = 0;
        int attempts = 0;
        bool placed = false;

        while (attempts < kMaxSpawnAttempts)
        {
            x = dist_x(rng_);
            y = dist_y(rng_);
            ++attempts;

            if (map.IsCellPassable(x, y) && !(x == player.x && y == player.y) &&
                !IsOccupiedByEnemy(enemies, x, y))
            {
                placed = true;
                break;
            }
        }

        if (placed)
        {
            Robot enemy_robot(true);
            AbilityType enemy_ability = (ability_dist(rng_) == 0)
                                            ? AbilityType::kHeal
                                            : AbilityType::kTeleport;
            enemy_robot.AddAbility(ability_factory.CreateAbility(enemy_ability));
            enemy_robot.ApplyEnemyScaling(target_rank, stat_multiplier);
            enemies.push_back(RobotActor{std::move(enemy_robot), x, y});
        }
    }

    return enemies;
}

std::vector<RobotFactory> MapGenerator::SpawnFactories(
    MapData &map,
    const RobotActor &player,
    const std::vector<RobotActor> &enemies,
    int count)
{
    std::vector<RobotFactory> factories;
    std::uniform_int_distribution<int> dist_x(1, map.GetWidth() - RobotFactory::kFactorySize - 1);
    std::uniform_int_distribution<int> dist_y(1, map.GetHeight() - RobotFactory::kFactorySize - 1);

    for (int i = 0; i < count; ++i)
    {
        int x = 0;
        int y = 0;
        bool is_valid_spot = false;
        int attempts = 0;

        while (!is_valid_spot && attempts < kMaxSpawnAttempts)
        {
            x = dist_x(rng_);
            y = dist_y(rng_);
            is_valid_spot = true;
            ++attempts;

            for (int dy = y; dy < y + RobotFactory::kFactorySize; ++dy)
            {
                for (int dx = x; dx < x + RobotFactory::kFactorySize; ++dx)
                {
                    if (!map.IsCellPassable(dx, dy) ||
                        (dx == player.x && dy == player.y) ||
                        IsOccupiedByEnemy(enemies, dx, dy))
                    {
                        is_valid_spot = false;
                        break;
                    }
                }
                if (!is_valid_spot)
                {
                    break;
                }
            }
        }

        if (is_valid_spot)
        {
            for (int dy = y; dy < y + RobotFactory::kFactorySize; ++dy)
            {
                for (int dx = x; dx < x + RobotFactory::kFactorySize; ++dx)
                {
                    map.SetCellPassable(dx, dy, false);
                }
            }
            factories.emplace_back(x, y, RobotFactory::kDefaultSpawnInterval);
        }
    }

    return factories;
}

bool MapGenerator::IsOccupiedByEnemy(const std::vector<RobotActor> &enemies,
                                     int x,
                                     int y) const
{
    for (const auto &enemy : enemies)
    {
        if (enemy.x == x && enemy.y == y)
        {
            return true;
        }
    }
    return false;
}
