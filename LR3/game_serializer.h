#pragma once
#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <vector>
#include "difficulty_settings.h"
#include "game_engine.h"
#include "logger.h"
#include "map_data.h"
#include "robot_actor.h"
#include "robot_factory.h"

class GameSerializer
{
public:
    explicit GameSerializer(ILogger *logger = nullptr);

    bool Save(const GameEngine &engine,
              const std::string &mode_name,
              const std::string &file_path,
              std::string &error_reason) const;

    bool Load(const std::string &file_path,
              const std::string &expected_mode_name,
              std::unique_ptr<GameEngine> &target_engine,
              std::string &error_reason) const;

private:
    static constexpr const char *kMagicHeader = "ROBOT_GAME_SAVE_V1";
    ILogger *logger_ = nullptr;

    void WriteDifficulty(std::ostream &out, const DifficultySettings &difficulty) const;
    void WriteMap(std::ostream &out, const MapData &map) const;
    void WriteFactories(std::ostream &out, const std::vector<RobotFactory> &factories) const;
    void WriteActor(std::ostream &out, const RobotActor &actor) const;

    DifficultySettings ReadDifficulty(std::istream &in) const;
    MapData ReadMap(std::istream &in) const;
    std::vector<RobotFactory> ReadFactories(std::istream &in, const MapData &map) const;
    RobotActor ReadActor(std::istream &in, bool expected_is_enemy, const MapData &map) const;

    void LogInfo(const std::string &message) const;
    void LogError(const std::string &message) const;
};
