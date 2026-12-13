#include "single_file_log_sink.h"
#include <stdexcept>

SingleFileLogSink::SingleFileLogSink(const std::string &file_path)
    : log_file_(file_path, std::ios::app)
{
    if (!log_file_.is_open())
    {
        throw std::runtime_error("Failed to open log file: " + file_path);
    }
}

void SingleFileLogSink::Write(LogLevel /*level*/, const std::string &formatted_entry)
{
    if (log_file_.is_open())
    {
        log_file_ << formatted_entry << '\n';
        log_file_.flush();
    }
}
