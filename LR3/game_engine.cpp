#include "game_engine.h"
#include <utility>
#include "ability_context.h"
#include "ability_factory.h"
#include "enemy_ai.h"
#include "status_factory.h"

GameEngine::GameEngine(MapData &&map,
                       RobotActor &&player,
                       std::vector<RobotActor> &&enemies,
                       std::vector<RobotFactory> &&factories,
                       int current_level,
                       DifficultySettings difficulty,
                       ILogger *logger)
    : map_(std::move(map)),
      player_(std::move(player)),
      enemies_(std::move(enemies)),
      factories_(std::move(factories)),
      current_level_(current_level),
      difficulty_(std::move(difficulty)),
      logger_(logger),
      rng_(std::random_device{}())
{
    player_moves_left_ = player_.robot.CanMove() ? player_.robot.GetSpeed() : 0;
    UpdateVisibility();
}

void GameEngine::LogGameInfo(const std::string &message) const
{
    if (logger_ != nullptr)
    {
        logger_->Log(LogLevel::kGameInfo, "[Level " + std::to_string(current_level_) + "] " + message);
    }
}

void GameEngine::LogGameError(const std::string &message) const
{
    if (logger_ != nullptr)
    {
        logger_->Log(LogLevel::kGameError, "[Level " + std::to_string(current_level_) + "] " + message);
    }
}

bool GameEngine::IsGameRunning() const { return state_ == GameState::kInProgress; }
GameEngine::GameState GameEngine::GetState() const { return state_; }
const MapData &GameEngine::GetMap() const { return map_; }
MapData &GameEngine::GetMutableMap() { return map_; }
const RobotActor &GameEngine::GetPlayer() const { return player_; }
RobotActor &GameEngine::GetMutablePlayer() { return player_; }
const std::vector<RobotActor> &GameEngine::GetEnemies() const { return enemies_; }
std::vector<RobotActor> &GameEngine::GetMutableEnemies() { return enemies_; }
const std::vector<RobotFactory> &GameEngine::GetFactories() const { return factories_; }
int GameEngine::GetPlayerMovesLeft() const { return player_moves_left_; }
void GameEngine::SetPlayerMovesLeft(int moves_left) { player_moves_left_ = moves_left; }
bool GameEngine::WasAbilityUsedThisTurn() const { return ability_used_this_turn_; }
void GameEngine::SetAbilityUsedThisTurn(bool used) { ability_used_this_turn_ = used; }
int GameEngine::GetCurrentLevel() const { return current_level_; }
const DifficultySettings &GameEngine::GetDifficultySettings() const { return difficulty_; }
const std::string &GameEngine::GetLastEventMessage() const { return last_event_message_; }

void GameEngine::SetLastEventMessage(const std::string &message)
{
    last_event_message_ = message;
}

bool GameEngine::UseActorAbility(RobotActor &caster,
                                 size_t ability_index,
                                 int target_x,
                                 int target_y)
{
    bool is_player = (&caster == &player_);
    const auto &abilities = caster.robot.GetAbilities();
    if (ability_index >= abilities.size() || caster.robot.IsDead())
    {
        if (is_player)
        {
            LogGameError("Invalid ability index selected.");
        }
        return false;
    }

    if (is_player &&
        difficulty_.HasModifier(GameModifier::kSingleAbilityPerTurn) &&
        ability_used_this_turn_)
    {
        last_event_message_ = "Modifier limit: only 1 ability per turn allowed!";
        LogGameError("Player attempted to use a second ability in one turn (blocked by modifier).");
        return false;
    }

    if (!caster.robot.TryUseAbility())
    {
        if (is_player)
        {
            last_event_message_ = "Overload blocked ability! Status cleared.";
            LogGameError("Player ability blocked by Overload status.");
        }
        else
        {
            LogGameInfo("Enemy ability blocked by Overload status.");
        }
        return false;
    }

    IAbility &ability = *abilities[ability_index];
    int cost = ability.GetEnergyCost();
    if (caster.robot.GetCurrentEnergy() < cost)
    {
        if (is_player)
        {
            last_event_message_ = "Not enough energy!";
            LogGameError("Player failed to use " + ability.GetName() + ": not enough energy.");
        }
        return false;
    }

    AbilityContext context{caster, map_, player_, enemies_, target_x, target_y};
    if (!ability.Execute(context))
    {
        if (is_player)
        {
            last_event_message_ = "Invalid target or out of range!";
            LogGameError("Player failed to use " + ability.GetName() +
                         " at target (" + std::to_string(target_x) + ", " +
                         std::to_string(target_y) + "): invalid target or out of range.");
        }
        return false;
    }

    caster.robot.SpendEnergy(cost);
    if (is_player)
    {
        ability_used_this_turn_ = true;
        LogGameInfo("Player used " + ability.GetName() +
                    " at (" + std::to_string(target_x) + ", " + std::to_string(target_y) + ").");
    }
    else
    {
        LogGameInfo("Enemy at (" + std::to_string(caster.x) + ", " + std::to_string(caster.y) +
                    ") used " + ability.GetName() + ".");
    }

    if (ability.GetType() == AbilityType::kTeleport)
    {
        ApplyCellStatuses(caster);
        if (is_player)
        {
            UpdateVisibility();
        }
    }

    CleanDeadEnemies();
    CheckEndConditions();
    return true;
}

void GameEngine::ApplyCellStatuses(RobotActor &actor)
{
    if (!map_.IsInBounds(actor.x, actor.y))
    {
        return;
    }

    Cell &cell = map_.GetCell(actor.x, actor.y);
    if (!cell.HasStatuses())
    {
        return;
    }

    StatusFactory factory;
    for (StatusType type : cell.GetStatuses())
    {
        actor.robot.ApplyStatus(factory.CreateStatus(type));
    }
    LogGameInfo(std::string(&actor == &player_ ? "Player" : "Enemy") +
                " triggered cell statuses at (" + std::to_string(actor.x) + ", " +
                std::to_string(actor.y) + ").");
    cell.RemoveRandomStatus(rng_);
}

bool GameEngine::TrySpawnEnemyNearFactory(const RobotFactory &factory)
{
    std::uniform_int_distribution<int> ability_dist(0, 1);
    AbilityFactory ability_factory;

    for (int y = factory.GetTopLeftY() - 1; y <= factory.GetBottomRightY() + 1; ++y)
    {
        for (int x = factory.GetTopLeftX() - 1; x <= factory.GetBottomRightX() + 1; ++x)
        {
            if (factory.Contains(x, y))
            {
                continue;
            }

            if (map_.IsInBounds(x, y) && map_.IsCellPassable(x, y) &&
                !(x == player_.x && y == player_.y) && !IsOccupiedByEnemy(x, y))
            {
                Robot enemy_robot(true);
                AbilityType type = (ability_dist(rng_) == 0)
                                       ? AbilityType::kHeal
                                       : AbilityType::kTeleport;
                enemy_robot.AddAbility(ability_factory.CreateAbility(type));
                int target_rank = 1 + (current_level_ - 1) + difficulty_.GetExtraEnemyRank();
                enemy_robot.ApplyEnemyScaling(target_rank, difficulty_.GetEnemyStatMultiplier());
                enemies_.push_back(RobotActor{std::move(enemy_robot), x, y});
                LogGameInfo("Factory spawned new enemy (Rank " + std::to_string(target_rank) +
                            ") at (" + std::to_string(x) + ", " + std::to_string(y) + ").");
                return true;
            }
        }
    }
    return false;
}

const RobotActor *GameEngine::GetEnemyAt(int x, int y) const
{
    for (const auto &enemy : enemies_)
    {
        if (enemy.x == x && enemy.y == y)
        {
            return &enemy;
        }
    }
    return nullptr;
}

bool GameEngine::IsOccupiedByEnemy(int x, int y) const
{
    return GetEnemyAt(x, y) != nullptr;
}

bool GameEngine::IsFactoryAt(int x, int y) const
{
    for (const auto &factory : factories_)
    {
        if (factory.Contains(x, y))
        {
            return true;
        }
    }
    return false;
}

void GameEngine::ProcessPlayerMove(int dx, int dy)
{
    if (!player_.robot.CanMove())
    {
        last_event_message_ = "You are slowed and cannot move this turn!";
        player_moves_left_ = 0;
        LogGameError("Player tried to move while slowed.");
        return;
    }

    int target_x = player_.x + dx;
    int target_y = player_.y + dy;

    if (!map_.IsInBounds(target_x, target_y))
    {
        last_event_message_ = "Cannot move outside map bounds!";
        LogGameError("Player attempted to move out of map bounds to (" +
                     std::to_string(target_x) + ", " + std::to_string(target_y) + ").");
        return;
    }

    if (!map_.IsCellPassable(target_x, target_y))
    {
        last_event_message_ = "Cell is impassable!";
        LogGameError("Player attempted to move onto impassable cell (" +
                     std::to_string(target_x) + ", " + std::to_string(target_y) + ").");
        return;
    }

    for (auto &enemy : enemies_)
    {
        if (enemy.x == target_x && enemy.y == target_y)
        {
            player_.robot.Interact(enemy.robot);
            player_moves_left_ = 0;
            LogGameInfo("Player attacked enemy at (" + std::to_string(target_x) + ", " +
                        std::to_string(target_y) + ") for " +
                        std::to_string(player_.robot.GetAttackDmg()) + " dmg.");
            CleanDeadEnemies();
            CheckEndConditions();
            return;
        }
    }

    int cost = map_.GetCellCost(target_x, target_y);
    if (player_moves_left_ < cost)
    {
        last_event_message_ = "Not enough movement points for difficult terrain!";
        LogGameError("Player lacked movement points (" + std::to_string(player_moves_left_) +
                     " < " + std::to_string(cost) + ") to enter (" +
                     std::to_string(target_x) + ", " + std::to_string(target_y) + ").");
        return;
    }

    player_.x = target_x;
    player_.y = target_y;
    player_moves_left_ -= cost;
    LogGameInfo("Player moved to (" + std::to_string(player_.x) + ", " +
                std::to_string(player_.y) + ").");
    ApplyCellStatuses(player_);
    UpdateVisibility();
    CheckEndConditions();
}

void GameEngine::ProcessFactoriesTurn()
{
    for (auto &factory : factories_)
    {
        if (factory.Tick())
        {
            TrySpawnEnemyNearFactory(factory);
        }
    }
}

void GameEngine::ApplyRandomTurnStatusToPlayer()
{
    if (!difficulty_.HasModifier(GameModifier::kRandomStatusEachTurn) || player_.robot.IsDead())
    {
        return;
    }

    std::uniform_int_distribution<int> dist(0, 4);
    StatusType random_type = static_cast<StatusType>(dist(rng_));
    StatusFactory factory;
    player_.robot.ApplyStatus(factory.CreateStatus(random_type));
    LogGameInfo("Difficulty modifier applied random status to player at turn end.");
}

void GameEngine::CleanDeadEnemies()
{
    for (auto it = enemies_.begin(); it != enemies_.end();)
    {
        if (it->robot.IsDead())
        {
            int prev_level = player_.robot.GetLevel();
            player_.robot.AddXp(kKillXpReward);
            LogGameInfo("Enemy destroyed at (" + std::to_string(it->x) + ", " +
                        std::to_string(it->y) + "). Player gained " +
                        std::to_string(kKillXpReward) + " XP.");
            if (player_.robot.GetLevel() > prev_level)
            {
                LogGameInfo("Player ranked up to Level " +
                            std::to_string(player_.robot.GetLevel()) + "!");
            }
            it = enemies_.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void GameEngine::CheckEndConditions()
{
    if (player_.robot.IsDead())
    {
        state_ = GameState::kPlayerLost;
        LogGameInfo("Player robot destroyed. Game over.");
    }
    else if (enemies_.empty())
    {
        state_ = GameState::kPlayerWon;
        LogGameInfo("All enemies on level " + std::to_string(current_level_) + " eliminated.");
    }
}

void GameEngine::Step(Command command)
{
    if (state_ != GameState::kInProgress)
    {
        return;
    }

    last_event_message_.clear();

    switch (command)
    {
    case Command::kMoveUp:
        ProcessPlayerMove(0, -1);
        break;
    case Command::kMoveDown:
        ProcessPlayerMove(0, 1);
        break;
    case Command::kMoveLeft:
        ProcessPlayerMove(-1, 0);
        break;
    case Command::kMoveRight:
        ProcessPlayerMove(1, 0);
        break;
    case Command::kSkip:
        player_moves_left_ = 0;
        LogGameInfo("Player skipped remaining movement.");
        break;
    case Command::kMainMenu:
        state_ = GameState::kReturnToMenu;
        return;
    case Command::kQuit:
        state_ = GameState::kQuit;
        return;
    default:
        last_event_message_ = "Unknown command!";
        LogGameError("Unknown input command received.");
        return;
    }

    if (state_ != GameState::kInProgress || player_moves_left_ > 0)
    {
        return;
    }

    ProcessEnemiesAndEndTurn();
}

void GameEngine::ProcessEnemiesAndEndTurn()
{
    EnemyAi ai;
    ai.ProcessTurn(*this);
    LogGameInfo("Enemies completed their turn.");

    ProcessFactoriesTurn();

    player_.robot.ProcessTurnEndStatuses();
    for (auto &enemy : enemies_)
    {
        enemy.robot.ProcessTurnEndStatuses();
    }

    ApplyRandomTurnStatusToPlayer();

    CleanDeadEnemies();
    CheckEndConditions();

    if (state_ != GameState::kInProgress)
    {
        return;
    }

    player_.robot.RestoreEnergyTurn();
    for (auto &enemy : enemies_)
    {
        enemy.robot.RestoreEnergyTurn();
    }

    player_.robot.AddHp(kTurnHpRegen);
    ability_used_this_turn_ = false;
    player_moves_left_ = player_.robot.CanMove() ? player_.robot.GetSpeed() : 0;
}

bool GameEngine::IsCellVisible(int x, int y) const
{
    int dx = player_.x - x;
    int dy = player_.y - y;
    int range = player_.robot.GetVisionRange();
    return (dx * dx + dy * dy) <= (range * range);
}

void GameEngine::UpdateVisibility()
{
    int range = player_.robot.GetVisionRange();
    for (int y = player_.y - range; y <= player_.y + range; ++y)
    {
        for (int x = player_.x - range; x <= player_.x + range; ++x)
        {
            if (map_.IsInBounds(x, y) && IsCellVisible(x, y))
            {
                map_.GetCell(x, y).SetExplored(true);
            }
        }
    }
}
