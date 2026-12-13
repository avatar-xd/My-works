#pragma once
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "ability_factory.h"
#include "difficulty_settings.h"
#include "game_engine.h"
#include "inventory.h"
#include "render_types.h"

template <typename RenderStrategy>
class Visualizer
{
public:
    Visualizer() = default;

    explicit Visualizer(const RenderStrategy &strategy) : strategy_(strategy) {}

    void CycleRenderMode()
    {
        switch (render_mode_)
        {
        case RenderMode::kStandard:
            render_mode_ = RenderMode::kHighlightEnemies;
            break;
        case RenderMode::kHighlightEnemies:
            render_mode_ = RenderMode::kHighlightImpassable;
            break;
        case RenderMode::kHighlightImpassable:
            render_mode_ = RenderMode::kHighlightStatusCells;
            break;
        case RenderMode::kHighlightStatusCells:
            render_mode_ = RenderMode::kStandard;
            break;
        }
    }

    RenderMode GetRenderMode() const
    {
        return render_mode_;
    }

    std::string GetRenderModeName() const
    {
        switch (render_mode_)
        {
        case RenderMode::kStandard:
            return "Standard";
        case RenderMode::kHighlightEnemies:
            return "Highlight Enemies";
        case RenderMode::kHighlightImpassable:
            return "Highlight Impassable";
        case RenderMode::kHighlightStatusCells:
            return "Highlight Status Cells";
        }
        return "Standard";
    }

    void Render(const GameEngine &engine,
                int current_level,
                int total_levels,
                const DifficultySettings &difficulty,
                const std::string &controls_hint) const
    {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif

        std::cout << "Level: " << current_level;
        if (total_levels > 0)
        {
            std::cout << " / " << total_levels;
        }
        else
        {
            std::cout << " (Endless)";
        }
        std::cout << " | Difficulty: [" << difficulty.GetDifficultyName() << "]"
                  << " | View Mode: [" << GetRenderModeName() << "]\n";

        RenderMapGrid(engine);
        RenderPlayerStats(engine, difficulty);

        if (!engine.GetLastEventMessage().empty())
        {
            std::cout << " >> " << engine.GetLastEventMessage() << '\n';
        }
        std::cout << controls_hint << '\n';
    }

    void RenderMessage(const std::string &message) const
    {
        std::cout << message << '\n';
    }

    void RenderMainMenu() const
    {
        std::cout << "\n========= ROBOT ARENA =========\n";
        std::cout << " [1] New Game\n";
        std::cout << " [2] Load Game\n";
        std::cout << " [3] Exit\n";
        std::cout << "Enter choice number: ";
    }

    void RenderDifficultyMenu() const
    {
        std::cout << "\n====== SELECT DIFFICULTY ======\n";
        std::cout << " [1] Easy   (0.8x Enemy Stats, 1 Random Modifier)\n";
        std::cout << " [2] Normal (1.0x Enemy Stats, 2 Random Modifiers)\n";
        std::cout << " [3] Hard   (1.4x Enemy Stats, 3 Random Modifiers)\n";
        std::cout << "Enter choice number: ";
    }

    void RenderInitialAbilityMenu(const std::vector<AbilityType> &options) const
    {
        AbilityFactory factory;
        std::cout << "\n=== CHOOSE YOUR STARTING ABILITY ===\n";
        for (size_t i = 0; i < options.size(); ++i)
        {
            auto temp_ability = factory.CreateAbility(options[i]);
            std::cout << " [" << (i + 1) << "] " << temp_ability->GetName() << '\n';
        }
        std::cout << "Enter choice number: ";
    }

    void RenderRankUpMenu(const Robot &player_robot,
                          const std::vector<AbilityType> &unlearned_abilities,
                          bool allow_upgrades) const
    {
        AbilityFactory factory;
        const auto &current_abilities = player_robot.GetAbilities();

        std::cout << "\n*** LEVEL UP! Rank " << player_robot.GetLevel() << " ***\n";
        int option_idx = 1;
        if (allow_upgrades)
        {
            std::cout << "Upgrade existing ability:\n";
            for (size_t i = 0; i < current_abilities.size(); ++i)
            {
                std::cout << " [" << option_idx++ << "] Upgrade: Lv."
                          << current_abilities[i]->GetLevel()
                          << " " << current_abilities[i]->GetName() << '\n';
            }
        }
        else
        {
            std::cout << "(Modifier active: Ability upgrades are disabled)\n";
        }

        if (!unlearned_abilities.empty())
        {
            std::cout << "Learn a new ability:\n";
            for (size_t j = 0; j < unlearned_abilities.size(); ++j)
            {
                auto temp_ability = factory.CreateAbility(unlearned_abilities[j]);
                std::cout << " [" << option_idx++ << "] Learn: " << temp_ability->GetName() << '\n';
            }
        }
        std::cout << "Enter choice number: ";
    }

private:
    RenderStrategy strategy_;
    RenderMode render_mode_ = RenderMode::kStandard;

    void PrintGlyph(const CellGlyph &glyph) const
    {
        if (!glyph.ansi_color.empty())
        {
            std::cout << glyph.ansi_color << glyph.symbol << "\033[0m";
        }
        else
        {
            std::cout << glyph.symbol;
        }
    }

    void RenderMapGrid(const GameEngine &engine) const
    {
        const auto &map = engine.GetMap();
        const auto &player = engine.GetPlayer();

        std::cout << "   ";
        for (int x = 0; x < map.GetWidth(); ++x)
        {
            std::cout << (x % 10);
        }
        std::cout << '\n';

        for (int y = 0; y < map.GetHeight(); ++y)
        {
            std::cout << std::setw(2) << y << ' ';
            for (int x = 0; x < map.GetWidth(); ++x)
            {
                const Cell &cell = map.GetCell(x, y);
                if (!cell.IsExplored())
                {
                    std::cout << ' ';
                    continue;
                }
                if (player.x == x && player.y == y)
                {
                    PrintGlyph(strategy_.GetGlyph(VisualEntity::kPlayer, render_mode_, 'P'));
                    continue;
                }
                if (engine.IsFactoryAt(x, y))
                {
                    PrintGlyph(strategy_.GetGlyph(VisualEntity::kFactory, render_mode_, 'F'));
                    continue;
                }
                if (!map.IsCellPassable(x, y))
                {
                    PrintGlyph(strategy_.GetGlyph(VisualEntity::kWall, render_mode_, '#'));
                    continue;
                }
                if (!engine.IsCellVisible(x, y))
                {
                    std::cout << ' ';
                    continue;
                }
                if (engine.GetEnemyAt(x, y) != nullptr)
                {
                    PrintGlyph(strategy_.GetGlyph(VisualEntity::kEnemy, render_mode_, 'E'));
                    continue;
                }

                bool is_swamp = map.GetCellCost(x, y) > 1;
                char base_char = is_swamp ? '~' : '.';
                if (cell.HasStatuses())
                {
                    PrintGlyph(strategy_.GetGlyph(VisualEntity::kStatusCell, render_mode_, base_char));
                }
                else
                {
                    VisualEntity terrain = is_swamp ? VisualEntity::kSwamp : VisualEntity::kFloor;
                    PrintGlyph(strategy_.GetGlyph(terrain, render_mode_, base_char));
                }
            }
            std::cout << '\n';
        }
    }

    void RenderPlayerStats(const GameEngine &engine,
                           const DifficultySettings &difficulty) const
    {
        const auto &player = engine.GetPlayer();
        std::cout << "============== STATUS ==============\n";
        std::cout << " POS:    (" << player.x << ", " << player.y << ")\n";
        std::cout << " LEVEL:  " << player.robot.GetLevel() << '\n';
        std::cout << " HP:     " << player.robot.GetCurrentHp() << " / " << player.robot.GetMaxHp() << '\n';
        std::cout << " ENERGY: " << player.robot.GetCurrentEnergy() << " / " << player.robot.GetMaxEnergy() << '\n';
        std::cout << " XP:     " << player.robot.GetCurrentXp() << " / " << player.robot.GetNewLevelXp() << '\n';
        std::cout << " DAMAGE: " << player.robot.GetAttackDmg() << '\n';
        std::cout << " SPEED:  " << player.robot.GetSpeed()
                  << " (Moves left: " << engine.GetPlayerMovesLeft() << ")\n";

        std::cout << " EFFECTS:";
        const auto &statuses = player.robot.GetStatuses();
        if (statuses.empty())
        {
            std::cout << " None";
        }
        else
        {
            for (const auto &status : statuses)
            {
                switch (status->GetType())
                {
                case StatusType::kSlow:
                    std::cout << " [SLOW]";
                    break;
                case StatusType::kOverload:
                    std::cout << " [OVERLOAD]";
                    break;
                case StatusType::kBurn:
                    std::cout << " [BURN]";
                    break;
                case StatusType::kShield:
                    std::cout << " [SHIELD]";
                    break;
                case StatusType::kAttackBoost:
                    std::cout << " [ATK+]";
                    break;
                case StatusType::kItemDrop:
                    break;
                }
            }
        }
        std::cout << '\n';

        std::cout << " MODIFIERS:";
        if (difficulty.GetActiveModifiers().empty())
        {
            std::cout << " None";
        }
        else
        {
            for (GameModifier mod : difficulty.GetActiveModifiers())
            {
                std::cout << "\n   * " << difficulty.GetModifierDescription(mod);
            }
        }
        std::cout << '\n';

        std::cout << "------------ ABILITIES -------------\n";
        const auto &abilities = player.robot.GetAbilities();
        for (size_t i = 0; i < abilities.size(); ++i)
        {
            std::cout << " [" << (i + 1) << "] Lv." << abilities[i]->GetLevel()
                      << " " << abilities[i]->GetName() << '\n';
        }

        std::cout << "------------ INVENTORY -------------\n";
        const Inventory *inventory = player.robot.GetInventory();
        if (inventory == nullptr || inventory->IsEmpty())
        {
            std::cout << " (Empty)\n";
        }
        else
        {
            const auto &items = inventory->GetItems();
            for (size_t i = 0; i < items.size(); ++i)
            {
                std::cout << " [" << (i + 1) << "] " << items[i]->GetName() << '\n';
            }
        }
        std::cout << "====================================\n";
    }
};
