#include "game_launcher.h"
#include <iostream>
#include <utility>
#include "endless_levels_strategy.h"
#include "file_render_strategy.h"
#include "fixed_levels_strategy.h"
#include "game.h"
#include "game_logger.h"
#include "random_levels_strategy.h"
#include "single_file_log_sink.h"
#include "split_file_log_sink.h"
#include "standard_render_strategy.h"

int GameLauncher::ReadMenuOption(int min_val, int max_val) const
{
    int val = min_val;
    while (true)
    {
        if (std::cin >> val && val >= min_val && val <= max_val)
        {
            return val;
        }
        if (std::cin.eof())
        {
            return min_val;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Enter a number between " << min_val << " and " << max_val << ": ";
    }
}

LogLevel GameLauncher::SelectLogLevels() const
{
    std::cout << "=== LOGGING LEVELS CONFIGURATION ===\n"
              << " [1] None (No logging)\n"
              << " [2] Errors only (Program + Game errors)\n"
              << " [3] Program events only (Program Info + Program Errors)\n"
              << " [4] Game events only (Game Info + Game Errors)\n"
              << " [5] All events (Program + Game Info & Errors)\n"
              << "Select logging mask: ";
    int choice = ReadMenuOption(1, 5);
    switch (choice)
    {
    case 1:
        return LogLevel::kNone;
    case 2:
        return LogLevel::kProgramError | LogLevel::kGameError;
    case 3:
        return LogLevel::kProgramInfo | LogLevel::kProgramError;
    case 4:
        return LogLevel::kGameInfo | LogLevel::kGameError;
    default:
        return LogLevel::kAll;
    }
}

bool GameLauncher::SelectSplitLogs() const
{
    std::cout << "\n=== LOG FILE OUTPUT MODE ===\n"
              << " [1] Single file (game.log)\n"
              << " [2] Split files (game_info.log & game_errors.log)\n"
              << "Select log output: ";
    return ReadMenuOption(1, 2) == 2;
}

int GameLauncher::SelectRenderChoice() const
{
    std::cout << "\n=== VISUALIZATION STRATEGY ===\n"
              << " [1] Standard built-in visualization\n"
              << " [2] File-configured visualization (visual_config.cfg)\n"
              << "Select visualization: ";
    return ReadMenuOption(1, 2);
}

int GameLauncher::SelectModeChoice() const
{
    std::cout << "\n=== LEVEL GENERATION STRATEGY ===\n"
              << " [1] Fixed levels from files (level_1.map, level_2.map)\n"
              << " [2] Random levels (3 levels, scaling difficulty)\n"
              << " [3] Endless mode (infinite scaling levels)\n"
              << "Select game mode: ";
    return ReadMenuOption(1, 3);
}

template <typename LevelStrategy, typename RenderStrategy>
void GameLauncher::StartWithLogger(LevelStrategy &&level_strategy,
                                   RenderStrategy &&render_strategy,
                                   LogLevel log_levels,
                                   bool split_logs) const
{
    if (split_logs)
    {
        GameLogger<SplitFileLogSink> logger(log_levels, "game_info.log", "game_errors.log");
        Game<LevelStrategy, RenderStrategy> game(
            std::forward<LevelStrategy>(level_strategy),
            std::forward<RenderStrategy>(render_strategy),
            "controls.cfg",
            &logger);
        game.Run();
    }
    else
    {
        GameLogger<SingleFileLogSink> logger(log_levels, "game.log");
        Game<LevelStrategy, RenderStrategy> game(
            std::forward<LevelStrategy>(level_strategy),
            std::forward<RenderStrategy>(render_strategy),
            "controls.cfg",
            &logger);
        game.Run();
    }
}

template <typename LevelStrategy>
void GameLauncher::StartWithRender(LevelStrategy &&level_strategy,
                                   int render_choice,
                                   LogLevel log_levels,
                                   bool split_logs) const
{
    if (render_choice == 2)
    {
        StartWithLogger(std::forward<LevelStrategy>(level_strategy),
                        FileRenderStrategy("visual_config.cfg"),
                        log_levels,
                        split_logs);
    }
    else
    {
        StartWithLogger(std::forward<LevelStrategy>(level_strategy),
                        StandardRenderStrategy{},
                        log_levels,
                        split_logs);
    }
}

void GameLauncher::Launch() const
{
    LogLevel log_levels = SelectLogLevels();
    bool split_logs = SelectSplitLogs();
    int render_choice = SelectRenderChoice();
    int mode_choice = SelectModeChoice();

    if (mode_choice == 1)
    {
        StartWithRender(FixedLevelsStrategy({"level_1.map", "level_2.map"}),
                        render_choice,
                        log_levels,
                        split_logs);
    }
    else if (mode_choice == 2)
    {
        StartWithRender(RandomLevelsStrategy<3>{},
                        render_choice,
                        log_levels,
                        split_logs);
    }
    else
    {
        StartWithRender(EndlessLevelsStrategy{},
                        render_choice,
                        log_levels,
                        split_logs);
    }
}
