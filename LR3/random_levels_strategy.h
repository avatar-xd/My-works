#pragma once
#include <string>
#include <utility>
#include "ability_type.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "logger.h"
#include "map_generator.h"
#include "robot.h"

template <int TotalLevels>
class RandomLevelsStrategy
{
    static_assert(TotalLevels > 0, "TotalLevels must be greater than zero!");

public:
    RandomLevelsStrategy() = default;

    int GetTotalLevels() const
    {
        return TotalLevels;
    }

    bool HasNextLevel(int current_level) const
    {
        return current_level >= 1 && current_level < TotalLevels;
    }

    std::string GetModeName() const
    {
        return "Random Levels (" + std::to_string(TotalLevels) + ")";
    }

    GameEngine CreateFirstLevel(AbilityType initial_ability,
                                const DifficultySettings &difficulty,
                                ILogger *logger = nullptr) const
    {
        MapGenerator generator;
        return generator.CreateScaledLevel(1, initial_ability, difficulty, logger);
    }

    GameEngine CreateNextLevel(int next_level,
                               Robot &&existing_player,
                               const DifficultySettings &difficulty,
                               ILogger *logger = nullptr) const
    {
        MapGenerator generator;
        return generator.BuildLevelWithExistingPlayer(
            next_level, std::move(existing_player), difficulty, logger);
    }
};
