#pragma once
#include <string>
#include <vector>
#include "ability_type.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "logger.h"
#include "robot.h"

class FixedLevelsStrategy
{
public:
    explicit FixedLevelsStrategy(std::vector<std::string> level_files = {
                                     "level_1.map",
                                     "level_2.map"});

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

private:
    std::vector<std::string> level_files_;

    GameEngine LoadLevelFromFile(const std::string &file_path,
                                 int level_number,
                                 Robot &&player_robot,
                                 const DifficultySettings &difficulty,
                                 ILogger *logger) const;
};
