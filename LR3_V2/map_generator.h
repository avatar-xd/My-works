#pragma once
#include <random>
#include <vector>
#include "ability_type.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "logger.h"
#include "map_data.h"
#include "robot_actor.h"
#include "robot_factory.h"

class MapGenerator
{
public:
    static constexpr int kDefaultMapHeight = 15;
    static constexpr int kDefaultMapWidth = 15;
    static constexpr int kDefaultEnemiesCount = 3;
    static constexpr int kDefaultFactoriesCount = 1;

    MapGenerator();

    GameEngine CreateDefaultLevel(int height, int width, AbilityType initial_player_ability);
    GameEngine CreateScaledLevel(int level_number,
                                 AbilityType initial_player_ability,
                                 const DifficultySettings &difficulty,
                                 ILogger *logger = nullptr);
    GameEngine BuildLevelWithExistingPlayer(int level_number,
                                           Robot &&existing_player,
                                           const DifficultySettings &difficulty,
                                           ILogger *logger = nullptr);

private:
    static constexpr int kMaxSpawnAttempts = 100;
    static constexpr int kDifficultTerrainCost = 2;

    std::mt19937 rng_;

    void GenerateTerrain(MapData &map, int level_number);
    RobotActor SpawnPlayer(const MapData &map, AbilityType initial_ability) const;
    std::vector<RobotActor> SpawnEnemies(const MapData &map,
                                         const RobotActor &player,
                                         int count,
                                         int target_rank,
                                         double stat_multiplier);
    std::vector<RobotFactory> SpawnFactories(MapData &map,
                                             const RobotActor &player,
                                             const std::vector<RobotActor> &enemies,
                                             int count);
    bool IsOccupiedByEnemy(const std::vector<RobotActor> &enemies,
                           int x,
                           int y) const;
};
