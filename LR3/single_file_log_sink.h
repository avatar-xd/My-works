#pragma once
#include <fstream>
#include <string>
#include "log_level.h"

class SingleFileLogSink
{
public:
    explicit SingleFileLogSink(const std::string &file_path = "game.log");
    void Write(LogLevel level, const std::string &formatted_entry);

private:
    std::ofstream log_file_;
};
