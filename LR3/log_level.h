#pragma once
#include <cstdint>

enum class LogLevel : uint32_t
{
    kNone = 0,
    kProgramInfo = 1u << 0,   // 1: старт, загрузка, сохранение, выход в меню
    kGameInfo = 1u << 1,      // 2: ходы, атаки, способности, ранг, уровни
    kProgramError = 1u << 2,  // 4: ошибки файлов, битый конфиг/сохранение
    kGameError = 1u << 3,     // 8: невалидный ход, цель, нехватка энергии
    kAll = kProgramInfo | kGameInfo | kProgramError | kGameError
};

inline LogLevel operator|(LogLevel lhs, LogLevel rhs)
{
    return static_cast<LogLevel>(
        static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs));
}

inline LogLevel operator&(LogLevel lhs, LogLevel rhs)
{
    return static_cast<LogLevel>(
        static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs));
}

inline LogLevel &operator|=(LogLevel &lhs, LogLevel rhs)
{
    lhs = lhs | rhs;
    return lhs;
}

inline bool HasLogFlag(LogLevel mask, LogLevel flag)
{
    return (static_cast<uint32_t>(mask) & static_cast<uint32_t>(flag)) != 0;
}
