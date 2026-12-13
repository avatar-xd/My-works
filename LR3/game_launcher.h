#pragma once
#include <string>
#include "log_level.h"

class GameLauncher
{
public:
    GameLauncher() = default;
    void Launch() const;

private:
    int ReadMenuOption(int min_val, int max_val) const;
    LogLevel SelectLogLevels() const;
    bool SelectSplitLogs() const;
    int SelectRenderChoice() const;
    int SelectModeChoice() const;

    template <typename LevelStrategy, typename RenderStrategy>
    void StartWithLogger(LevelStrategy &&level_strategy,
                         RenderStrategy &&render_strategy,
                         LogLevel log_levels,
                         bool split_logs) const;

    template <typename LevelStrategy>
    void StartWithRender(LevelStrategy &&level_strategy,
                         int render_choice,
                         LogLevel log_levels,
                         bool split_logs) const;
};
