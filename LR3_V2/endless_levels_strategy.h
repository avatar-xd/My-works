#pragma once
#include <string>
#include "ability_type.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "logger.h"
#include "robot.h"

class EndlessLevelsStrategy
{
public:
    EndlessLevelsStrategy() = default;

    int GetTotalLevels() const;
    bool HasNextLevel(int current_level) const;
    std::string GetModeName() const;

    GameEngine CreateFirstLevel(AbilityType initial_ability,
                                const DifficultySettings &difficulty,
                                ILogger *logger = nullptr) const;
    GameEngine CreateNextLevel(int next_level,
                               Robot &&existing_player,
                               const DifficultySettings &difficulty,
                               ILogger *logger = nullptr) const;
};
