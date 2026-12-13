#include "split_file_log_sink.h"
#include <stdexcept>

SplitFileLogSink::SplitFileLogSink(const std::string &info_file_path,
                                   const std::string &error_file_path)
    : info_file_(info_file_path, std::ios::app),
      error_file_(error_file_path, std::ios::app)
{
    if (!info_file_.is_open())
    {
        throw std::runtime_error("Failed to open info log file: " + info_file_path);
    }
    if (!error_file_.is_open())
    {
        throw std::runtime_error("Failed to open error log file: " + error_file_path);
    }
}

void SplitFileLogSink::Write(LogLevel level, const std::string &formatted_entry)
{
    bool is_error = (level == LogLevel::kProgramError || level == LogLevel::kGameError);
    std::ofstream &target = is_error ? error_file_ : info_file_;
    if (target.is_open())
    {
        target << formatted_entry << '\n';
        target.flush();
    }
}
