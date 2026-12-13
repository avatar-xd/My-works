#pragma once
#include <string>
#include "log_level.h"

class ILogger
{
public:
    virtual ~ILogger() = default;
    virtual void Log(LogLevel level, const std::string &message) = 0;
    virtual LogLevel GetEnabledLevels() const = 0;
    virtual void SetEnabledLevels(LogLevel levels) = 0;
};
