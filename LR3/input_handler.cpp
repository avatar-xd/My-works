#include "input_handler.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr size_t kRequiredCommandsCount = 12;
}

InputHandler::InputHandler(const std::string &config_path, ILogger *logger)
    : logger_(logger)
{
    std::string error_reason;
    if (!LoadControlsFromFile(config_path, error_reason))
    {
        LoadDefaultControls();
        std::string warning = "Warning: Invalid or missing '" + config_path +
                              "' (" + error_reason + "). Default controls applied.";
        std::cout << warning << '\n';
        if (logger_ != nullptr)
        {
            logger_->Log(LogLevel::kProgramError, warning);
        }
    }
    else if (logger_ != nullptr)
    {
        logger_->Log(LogLevel::kProgramInfo,
                     "Controls configuration loaded successfully from " + config_path);
    }
}

void InputHandler::LoadDefaultControls()
{
    key_to_command_.clear();
    command_to_key_.clear();

    const std::vector<std::pair<Command, char>> defaults = {
        {Command::kMoveUp, 'W'},
        {Command::kMoveDown, 'S'},
        {Command::kMoveLeft, 'A'},
        {Command::kMoveRight, 'D'},
        {Command::kUseAbility, 'F'},
        {Command::kUseItem, 'I'},
        {Command::kToggleRenderMode, 'V'},
        {Command::kSkip, 'X'},
        {Command::kSaveGame, 'K'},
        {Command::kLoadGame, 'L'},
        {Command::kMainMenu, 'M'},
        {Command::kQuit, 'Q'}};

    for (const auto &entry : defaults)
    {
        command_to_key_[entry.first] = entry.second;
        key_to_command_[entry.second] = entry.first;
    }
}

bool InputHandler::LoadControlsFromFile(const std::string &config_path,
                                        std::string &error_reason)
{
    std::ifstream file(config_path);
    if (!file.is_open())
    {
        error_reason = "file not found";
        return false;
    }

    std::unordered_map<char, Command> temp_key_to_cmd;
    std::unordered_map<Command, char> temp_cmd_to_key;
    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }
        std::istringstream iss(line);
        std::string cmd_name;
        std::string key_token;
        if (!(iss >> cmd_name >> key_token))
        {
            error_reason = "malformed line in config";
            return false;
        }
        std::string extra;
        if (iss >> extra)
        {
            error_reason = "multiple keys assigned to single command line";
            return false;
        }
        if (key_token.size() != 1 ||
            !std::isprint(static_cast<unsigned char>(key_token[0])))
        {
            error_reason = "invalid key token '" + key_token + "'";
            return false;
        }

        Command cmd = Command::kUnknown;
        if (!ParseCommandName(cmd_name, cmd))
        {
            error_reason = "unknown command '" + cmd_name + "'";
            return false;
        }

        char upper_key = static_cast<char>(
            std::toupper(static_cast<unsigned char>(key_token[0])));

        if (temp_cmd_to_key.find(cmd) != temp_cmd_to_key.end())
        {
            error_reason = "duplicate assignment for command '" + cmd_name + "'";
            return false;
        }
        if (temp_key_to_cmd.find(upper_key) != temp_key_to_cmd.end())
        {
            error_reason = std::string("key '") + upper_key + "' assigned to multiple commands";
            return false;
        }

        temp_cmd_to_key[cmd] = upper_key;
        temp_key_to_cmd[upper_key] = cmd;
    }

    if (temp_cmd_to_key.size() != kRequiredCommandsCount)
    {
        error_reason = "not all commands are assigned";
        return false;
    }

    command_to_key_ = std::move(temp_cmd_to_key);
    key_to_command_ = std::move(temp_key_to_cmd);
    return true;
}

bool InputHandler::ParseCommandName(const std::string &name, Command &out_command) const
{
    if (name == "MOVE_UP")
        out_command = Command::kMoveUp;
    else if (name == "MOVE_DOWN")
        out_command = Command::kMoveDown;
    else if (name == "MOVE_LEFT")
        out_command = Command::kMoveLeft;
    else if (name == "MOVE_RIGHT")
        out_command = Command::kMoveRight;
    else if (name == "USE_ABILITY")
        out_command = Command::kUseAbility;
    else if (name == "USE_ITEM")
        out_command = Command::kUseItem;
    else if (name == "TOGGLE_VIEW")
        out_command = Command::kToggleRenderMode;
    else if (name == "SKIP")
        out_command = Command::kSkip;
    else if (name == "SAVE")
        out_command = Command::kSaveGame;
    else if (name == "LOAD")
        out_command = Command::kLoadGame;
    else if (name == "MENU")
        out_command = Command::kMainMenu;
    else if (name == "QUIT")
        out_command = Command::kQuit;
    else
        return false;

    return true;
}

std::string InputHandler::CommandToDisplayName(Command command) const
{
    switch (command)
    {
    case Command::kMoveUp:
        return "Up";
    case Command::kMoveDown:
        return "Down";
    case Command::kMoveLeft:
        return "Left";
    case Command::kMoveRight:
        return "Right";
    case Command::kUseAbility:
        return "Ability";
    case Command::kUseItem:
        return "Inventory";
    case Command::kToggleRenderMode:
        return "View";
    case Command::kSkip:
        return "Skip";
    case Command::kSaveGame:
        return "Save";
    case Command::kLoadGame:
        return "Load";
    case Command::kMainMenu:
        return "Menu";
    case Command::kQuit:
        return "Quit";
    default:
        return "";
    }
}

std::string InputHandler::GetControlsSummary() const
{
    const std::vector<Command> order = {
        Command::kMoveUp, Command::kMoveLeft, Command::kMoveDown, Command::kMoveRight,
        Command::kUseAbility, Command::kUseItem, Command::kToggleRenderMode,
        Command::kSkip, Command::kSaveGame, Command::kLoadGame,
        Command::kMainMenu, Command::kQuit};

    std::ostringstream oss;
    oss << "Controls: ";
    for (size_t i = 0; i < order.size(); ++i)
    {
        auto it = command_to_key_.find(order[i]);
        if (it != command_to_key_.end())
        {
            oss << it->second << "-" << CommandToDisplayName(order[i]);
            if (i + 1 < order.size())
            {
                oss << ", ";
            }
        }
    }
    return oss.str();
}

Command InputHandler::ReadCommand() const
{
    char symbol = 0;
    if (!(std::cin >> symbol))
    {
        return Command::kQuit;
    }
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    auto it = key_to_command_.find(upper);
    if (it != key_to_command_.end())
    {
        return it->second;
    }
    return Command::kUnknown;
}

int InputHandler::ReadIntChoice(int min_value, int max_value) const
{
    int choice = 0;
    while (true)
    {
        if (std::cin >> choice && choice >= min_value && choice <= max_value)
        {
            return choice;
        }
        if (std::cin.eof())
        {
            return min_value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a number between "
                  << min_value << " and " << max_value << ": ";
    }
}

std::pair<int, int> InputHandler::ReadTargetCoordinates() const
{
    int x = 0;
    int y = 0;
    while (true)
    {
        std::cout << "Enter target coordinates (x y): ";
        if (std::cin >> x >> y)
        {
            return {x, y};
        }
        if (std::cin.eof())
        {
            return {0, 0};
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid coordinates format.\n";
    }
}

std::string InputHandler::ReadStringToken() const
{
    std::string token;
    if (std::cin >> token)
    {
        return token;
    }
    return "";
}
