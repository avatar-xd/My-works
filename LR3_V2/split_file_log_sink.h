#pragma once
#include <fstream>
#include <string>
#include "log_level.h"

class SplitFileLogSink
{
public:
    SplitFileLogSink(const std::string &info_file_path = "game_info.log",
                     const std::string &error_file_path = "game_errors.log");
    void Write(LogLevel level, const std::string &formatted_entry);

private:
    std::ofstream info_file_;
    std::ofstream error_file_;
};
