#pragma once
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "ability_factory.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "game_serializer.h"
#include "input_handler.h"
#include "logger.h"
#include "visualizer.h"

template <typename LevelStrategy, typename RenderStrategy>
class Game
{
public:
    Game(LevelStrategy level_strategy = LevelStrategy{},
         RenderStrategy render_strategy = RenderStrategy{},
         const std::string &controls_config_path = "controls.cfg",
         ILogger *logger = nullptr)
        : level_strategy_(std::move(level_strategy)),
          visualizer_(std::move(render_strategy)),
          input_handler_(controls_config_path, logger),
          serializer_(logger),
          logger_(logger) {}

    void Run()
    {
        LogProgramInfo("Application started. Mode: " + level_strategy_.GetModeName());
        bool running = true;
        while (running)
        {
            visualizer_.RenderMessage("Mode: " + level_strategy_.GetModeName());
            visualizer_.RenderMainMenu();
            int choice = input_handler_.ReadIntChoice(1, 3);
            if (choice == 1)
            {
                if (StartNewGame())
                {
                    running = RunSession();
                }
            }
            else if (choice == 2)
            {
                if (LoadSavedGame(false))
                {
                    running = RunSession();
                }
            }
            else
            {
                LogProgramInfo("User exited application from main menu.");
                running = false;
            }
        }
    }

private:
    LevelStrategy level_strategy_;
    Visualizer<RenderStrategy> visualizer_;
    InputHandler input_handler_;
    GameSerializer serializer_;
    ILogger *logger_ = nullptr;
    std::unique_ptr<GameEngine> engine_;

    void LogProgramInfo(const std::string &message) const
    {
        if (logger_ != nullptr)
        {
            logger_->Log(LogLevel::kProgramInfo, message);
        }
    }

    void LogProgramError(const std::string &message) const
    {
        if (logger_ != nullptr)
        {
            logger_->Log(LogLevel::kProgramError, message);
        }
    }

    DifficultySettings SelectDifficulty() const
    {
        visualizer_.RenderDifficultyMenu();
        int choice = input_handler_.ReadIntChoice(1, 3);
        DifficultyLevel level = DifficultyLevel::kNormal;
        if (choice == 1)
        {
            level = DifficultyLevel::kEasy;
        }
        else if (choice == 3)
        {
            level = DifficultyLevel::kHard;
        }

        DifficultySettings settings(level);
        std::mt19937 rng(std::random_device{}());
        settings.RollRandomModifiers(rng);

        visualizer_.RenderMessage("\nSelected difficulty: " + settings.GetDifficultyName());
        visualizer_.RenderMessage("Active random modifiers:");
        for (GameModifier mod : settings.GetActiveModifiers())
        {
            visualizer_.RenderMessage(" - " + settings.GetModifierDescription(mod));
        }
        visualizer_.RenderMessage("");
        return settings;
    }

    AbilityType SelectStartingAbility() const
    {
        AbilityFactory factory;
        std::vector<AbilityType> options = factory.GetAllAbilityTypes();
        visualizer_.RenderInitialAbilityMenu(options);
        int choice = input_handler_.ReadIntChoice(1, static_cast<int>(options.size()));
        return options[static_cast<size_t>(choice - 1)];
    }

    bool StartNewGame()
    {
        DifficultySettings difficulty = SelectDifficulty();
        AbilityType starting_ability = SelectStartingAbility();

        try
        {
            engine_ = std::make_unique<GameEngine>(
                level_strategy_.CreateFirstLevel(starting_ability, difficulty, logger_));
            LogProgramInfo("Started new game (" + level_strategy_.GetModeName() +
                           ", Difficulty: " + difficulty.GetDifficultyName() + ").");
            return true;
        }
        catch (const std::exception &ex)
        {
            std::string msg = std::string("Failed to start new game: ") + ex.what();
            visualizer_.RenderMessage(msg);
            LogProgramError(msg);
            return false;
        }
    }

    bool LoadSavedGame(bool in_active_session)
    {
        visualizer_.RenderMessage("Enter save file name (e.g. save.dat):");
        std::string file_path = input_handler_.ReadStringToken();
        LogProgramInfo("Attempting to load saved game from '" + file_path + "'.");

        std::string error_reason;
        if (serializer_.Load(file_path, level_strategy_.GetModeName(), engine_, error_reason))
        {
            visualizer_.RenderMessage("Game loaded successfully!");
            return true;
        }

        std::string msg = "Load failed: " + error_reason;
        if (in_active_session && engine_)
        {
            engine_->SetLastEventMessage(msg + " (Current game preserved)");
        }
        else
        {
            visualizer_.RenderMessage(msg);
        }
        return false;
    }

    void SaveCurrentGame()
    {
        if (!engine_)
        {
            return;
        }
        visualizer_.RenderMessage("Enter save file name (e.g. save.dat):");
        std::string file_path = input_handler_.ReadStringToken();
        LogProgramInfo("Attempting to save game to '" + file_path + "'.");

        std::string error_reason;
        if (serializer_.Save(*engine_, level_strategy_.GetModeName(), file_path, error_reason))
        {
            engine_->SetLastEventMessage("Game saved to '" + file_path + "'.");
        }
        else
        {
            engine_->SetLastEventMessage("Save failed: " + error_reason);
        }
    }

    bool RunSession()
    {
        while (engine_)
        {
            while (engine_->IsGameRunning())
            {
                HandlePendingRankUps();
                visualizer_.Render(*engine_,
                   engine_->GetCurrentLevel(),
                   level_strategy_.GetTotalLevels(),
                   engine_->GetDifficultySettings(),
                   input_handler_.GetControlsSummary());

                Command cmd = input_handler_.ReadCommand();
                if (cmd == Command::kUseAbility)
                {
                    HandleAbilityUse();
                }
                else if (cmd == Command::kUseItem)
                {
                    HandleInventoryUse();
                }
                else if (cmd == Command::kToggleRenderMode)
                {
                    visualizer_.CycleRenderMode();
                }
                else if (cmd == Command::kSaveGame)
                {
                    SaveCurrentGame();
                }
                else if (cmd == Command::kLoadGame)
                {
                    LoadSavedGame(true);
                }
                else
                {
                    engine_->Step(cmd);
                }
            }

            HandlePendingRankUps();
            GameEngine::GameState end_state = engine_->GetState();

            if (end_state == GameEngine::GameState::kPlayerWon)
            {
                int current_lvl = engine_->GetCurrentLevel();
                if (level_strategy_.HasNextLevel(current_lvl))
                {
                    int next_lvl = current_lvl + 1;
                    try
                    {
                        DifficultySettings diff = engine_->GetDifficultySettings();
                        Robot surviving_player = std::move(engine_->GetMutablePlayer().robot);
                        engine_ = std::make_unique<GameEngine>(
                            level_strategy_.CreateNextLevel(
                                next_lvl, std::move(surviving_player), diff, logger_));
                        engine_->SetLastEventMessage(
                            "Advanced to Level " + std::to_string(next_lvl) + "!");
                        LogProgramInfo("Player advanced to Level " + std::to_string(next_lvl) + ".");
                        continue;
                    }
                    catch (const std::exception &ex)
                    {
                        std::string err = std::string("Failed to load next level: ") + ex.what();
                        visualizer_.RenderMessage(err);
                        LogProgramError(err);
                        return true;
                    }
                }
                else
                {
                    visualizer_.Render(*engine_,
                        engine_->GetCurrentLevel(),
                        level_strategy_.GetTotalLevels(),
                        engine_->GetDifficultySettings(),
                        input_handler_.GetControlsSummary());
                    visualizer_.RenderMessage("Victory! You completed all levels in " +
                                              level_strategy_.GetModeName() + "!");
                    LogProgramInfo("Player won the game (" + level_strategy_.GetModeName() + ").");
                    return true;
                }
            }
            else if (end_state == GameEngine::GameState::kPlayerLost)
            {
                visualizer_.Render(*engine_,
                   engine_->GetCurrentLevel(),
                   level_strategy_.GetTotalLevels(),
                   engine_->GetDifficultySettings(),
                   input_handler_.GetControlsSummary());
                visualizer_.RenderMessage("Game Over! Your robot was destroyed on Level " +
                                          std::to_string(engine_->GetCurrentLevel()) + ".");
                LogProgramInfo("Player lost on Level " +
                               std::to_string(engine_->GetCurrentLevel()) + ".");
                return true;
            }
            else if (end_state == GameEngine::GameState::kReturnToMenu)
            {
                LogProgramInfo("Player returned to main menu.");
                return true;
            }
            else
            {
                LogProgramInfo("Player quit the game.");
                return false;
            }
        }
        return true;
    }

    void HandleAbilityUse()
    {
        RobotActor &player = engine_->GetMutablePlayer();
        const auto &abilities = player.robot.GetAbilities();
        if (abilities.empty())
        {
            return;
        }

        int ability_num = 1;
        if (abilities.size() > 1)
        {
            visualizer_.RenderMessage("Select ability number (1-" +
                                      std::to_string(abilities.size()) + "):");
            ability_num = input_handler_.ReadIntChoice(1, static_cast<int>(abilities.size()));
        }

        size_t index = static_cast<size_t>(ability_num - 1);
        int target_x = player.x;
        int target_y = player.y;

        if (abilities[index]->RequiresTarget())
        {
            auto coords = input_handler_.ReadTargetCoordinates();
            target_x = coords.first;
            target_y = coords.second;
        }

        if (engine_->UseActorAbility(player, index, target_x, target_y))
        {
            engine_->SetLastEventMessage("Ability used successfully!");
        }
    }

    void HandlePendingRankUps()
    {
        Robot &player_robot = engine_->GetMutablePlayer().robot;
        AbilityFactory factory;
        bool upgrades_disabled = engine_->GetDifficultySettings().HasModifier(
            GameModifier::kNoAbilityUpgrades);

        while (player_robot.HasPendingRankChoice())
        {
            const auto &current_abilities = player_robot.GetAbilities();
            std::vector<AbilityType> unlearned;
            for (AbilityType type : factory.GetAllAbilityTypes())
            {
                if (!player_robot.HasAbility(type))
                {
                    unlearned.push_back(type);
                }
            }

            if (upgrades_disabled && unlearned.empty())
            {
                player_robot.ConsumeRankChoice();
                engine_->SetLastEventMessage(
                    "Rank up! All abilities learned and upgrades are disabled by modifier.");
                engine_->LogGameInfo("Rank choice skipped: all abilities learned and upgrades disabled.");
                continue;
            }

            visualizer_.RenderRankUpMenu(player_robot, unlearned, !upgrades_disabled);

            if (!upgrades_disabled)
            {
                int total_options = static_cast<int>(current_abilities.size() + unlearned.size());
                int choice = input_handler_.ReadIntChoice(1, total_options);

                if (choice <= static_cast<int>(current_abilities.size()))
                {
                    size_t idx = static_cast<size_t>(choice - 1);
                    player_robot.UpgradeAbility(idx);
                    engine_->LogGameInfo("Player upgraded ability: " +
                                         current_abilities[idx]->GetName());
                }
                else
                {
                    size_t unlearned_idx =
                        static_cast<size_t>(choice - 1 - current_abilities.size());
                    auto new_ability = factory.CreateAbility(unlearned[unlearned_idx]);
                    engine_->LogGameInfo("Player learned new ability: " + new_ability->GetName());
                    player_robot.AddAbility(std::move(new_ability));
                }
            }
            else
            {
                int choice = input_handler_.ReadIntChoice(1, static_cast<int>(unlearned.size()));
                size_t unlearned_idx = static_cast<size_t>(choice - 1);
                auto new_ability = factory.CreateAbility(unlearned[unlearned_idx]);
                engine_->LogGameInfo("Player learned new ability: " + new_ability->GetName());
                player_robot.AddAbility(std::move(new_ability));
            }

            player_robot.ConsumeRankChoice();
        }
    }

    void HandleInventoryUse()
    {
        Robot &player_robot = engine_->GetMutablePlayer().robot;
        const Inventory *inventory = player_robot.GetInventory();
        if (inventory == nullptr || inventory->IsEmpty())
        {
            engine_->SetLastEventMessage("Inventory is empty!");
            engine_->LogGameError("Player tried to open empty inventory.");
            return;
        }

        visualizer_.RenderMessage("Select item number to use (1-" +
                                  std::to_string(inventory->GetSize()) + "):");
        int choice = input_handler_.ReadIntChoice(1, static_cast<int>(inventory->GetSize()));
        size_t idx = static_cast<size_t>(choice - 1);
        std::string item_name = inventory->GetItems()[idx]->GetName();
        if (player_robot.UseInventoryItem(idx))
        {
            engine_->SetLastEventMessage("Item used: " + item_name);
            engine_->LogGameInfo("Player used inventory item: " + item_name);
        }
    }
};
