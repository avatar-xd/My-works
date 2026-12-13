#pragma once
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include "logger.h"

template <typename SinkPolicy>
class GameLogger : public ILogger
{
public:
    explicit GameLogger(LogLevel enabled_levels = LogLevel::kAll)
        : enabled_levels_(enabled_levels) {}

    template <typename... Args>
    explicit GameLogger(LogLevel enabled_levels, Args &&...sink_args)
        : enabled_levels_(enabled_levels),
          sink_(std::forward<Args>(sink_args)...) {}

    void Log(LogLevel level, const std::string &message) override
    {
        if (!HasLogFlag(enabled_levels_, level))
        {
            return;
        }
        std::string entry = FormatTimestamp() + " [" + LevelToString(level) + "] " + message;
        sink_.Write(level, entry);
    }

    LogLevel GetEnabledLevels() const override
    {
        return enabled_levels_;
    }

    void SetEnabledLevels(LogLevel levels) override
    {
        enabled_levels_ = levels;
    }

private:
    LogLevel enabled_levels_;
    SinkPolicy sink_;

    std::string LevelToString(LogLevel level) const
    {
        switch (level)
        {
        case LogLevel::kProgramInfo:
            return "PROGRAM_INFO";
        case LogLevel::kGameInfo:
            return "GAME_INFO";
        case LogLevel::kProgramError:
            return "PROGRAM_ERROR";
        case LogLevel::kGameError:
            return "GAME_ERROR";
        default:
            return "UNKNOWN";
        }
    }

    std::string FormatTimestamp() const
    {
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm local_tm{};
#ifdef _WIN32
        localtime_s(&local_tm, &now_time);
#else
        localtime_r(&now_time, &local_tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
};
