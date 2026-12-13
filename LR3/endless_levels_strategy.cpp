#include "endless_levels_strategy.h"
#include <utility>
#include "map_generator.h"

int EndlessLevelsStrategy::GetTotalLevels() const
{
    return -1;
}

bool EndlessLevelsStrategy::HasNextLevel(int /*current_level*/) const
{
    return true;
}

std::string EndlessLevelsStrategy::GetModeName() const
{
    return "Endless Mode";
}

GameEngine EndlessLevelsStrategy::CreateFirstLevel(AbilityType initial_ability,
                                                   const DifficultySettings &difficulty,
                                                   ILogger *logger) const
{
    MapGenerator generator;
    return generator.CreateScaledLevel(1, initial_ability, difficulty, logger);
}

GameEngine EndlessLevelsStrategy::CreateNextLevel(int next_level,
                                                  Robot &&existing_player,
                                                  const DifficultySettings &difficulty,
                                                  ILogger *logger) const
{
    MapGenerator generator;
    return generator.BuildLevelWithExistingPlayer(
        next_level, std::move(existing_player), difficulty, logger);
}
