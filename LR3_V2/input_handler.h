#pragma once
#include <string>
#include <unordered_map>
#include <utility>
#include "command.h"
#include "logger.h"

class InputHandler
{
public:
    explicit InputHandler(const std::string &config_path = "controls.cfg",
                          ILogger *logger = nullptr);

    Command ReadCommand() const;
    int ReadIntChoice(int min_value, int max_value) const;
    std::pair<int, int> ReadTargetCoordinates() const;
    std::string ReadStringToken() const;
    std::string GetControlsSummary() const;

private:
    std::unordered_map<char, Command> key_to_command_;
    std::unordered_map<Command, char> command_to_key_;
    ILogger *logger_ = nullptr;

    void LoadDefaultControls();
    bool LoadControlsFromFile(const std::string &config_path, std::string &error_reason);
    bool ParseCommandName(const std::string &name, Command &out_command) const;
    std::string CommandToDisplayName(Command command) const;
};
