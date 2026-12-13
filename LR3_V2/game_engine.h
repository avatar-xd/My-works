#pragma once
#include <random>
#include <string>
#include <vector>
#include "command.h"
#include "difficulty_settings.h"
#include "logger.h"
#include "map_data.h"
#include "robot_actor.h"
#include "robot_factory.h"

class GameEngine
{
public:
    enum class GameState
    {
        kInProgress,
        kPlayerWon,
        kPlayerLost,
        kQuit,
        kReturnToMenu
    };

    GameEngine(MapData &&map,
               RobotActor &&player,
               std::vector<RobotActor> &&enemies,
               std::vector<RobotFactory> &&factories,
               int current_level = 1,
               DifficultySettings difficulty = DifficultySettings{},
               ILogger *logger = nullptr);

    void Step(Command command);
    bool UseActorAbility(RobotActor &caster, size_t ability_index, int target_x, int target_y);
    void ApplyCellStatuses(RobotActor &actor);
    void LogGameInfo(const std::string &message) const;
    void LogGameError(const std::string &message) const;

    bool IsGameRunning() const;
    GameState GetState() const;
    const MapData &GetMap() const;
    MapData &GetMutableMap();
    const RobotActor &GetPlayer() const;
    RobotActor &GetMutablePlayer();
    const std::vector<RobotActor> &GetEnemies() const;
    std::vector<RobotActor> &GetMutableEnemies();
    const std::vector<RobotFactory> &GetFactories() const;
    int GetPlayerMovesLeft() const;
    void SetPlayerMovesLeft(int moves_left);
    bool WasAbilityUsedThisTurn() const;
    void SetAbilityUsedThisTurn(bool used);
    int GetCurrentLevel() const;
    const DifficultySettings &GetDifficultySettings() const;
    const std::string &GetLastEventMessage() const;
    void SetLastEventMessage(const std::string &message);

    bool IsFactoryAt(int x, int y) const;
    bool IsCellVisible(int x, int y) const;
    bool IsOccupiedByEnemy(int x, int y) const;
    const RobotActor *GetEnemyAt(int x, int y) const;

private:
    static constexpr int kKillXpReward = 50;
    static constexpr int kTurnHpRegen = 5;

    MapData map_;
    RobotActor player_;
    std::vector<RobotActor> enemies_;
    std::vector<RobotFactory> factories_;
    int current_level_ = 1;
    DifficultySettings difficulty_;
    ILogger *logger_ = nullptr;
    GameState state_ = GameState::kInProgress;
    int player_moves_left_ = 0;
    bool ability_used_this_turn_ = false;
    std::string last_event_message_;
    std::mt19937 rng_;

    bool TrySpawnEnemyNearFactory(const RobotFactory &factory);
    void ProcessPlayerMove(int dx, int dy);
    void ProcessEnemiesAndEndTurn();
    void ProcessFactoriesTurn();
    void ApplyRandomTurnStatusToPlayer();
    void CleanDeadEnemies();
    void CheckEndConditions();
    void UpdateVisibility();
};
