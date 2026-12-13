#include "game_serializer.h"
#include <fstream>
#include <stdexcept>
#include <utility>
#include "ability_factory.h"
#include "item_factory.h"
#include "status_factory.h"

GameSerializer::GameSerializer(ILogger *logger) : logger_(logger) {}

void GameSerializer::LogInfo(const std::string &message) const
{
    if (logger_ != nullptr)
    {
        logger_->Log(LogLevel::kProgramInfo, message);
    }
}

void GameSerializer::LogError(const std::string &message) const
{
    if (logger_ != nullptr)
    {
        logger_->Log(LogLevel::kProgramError, message);
    }
}

bool GameSerializer::Save(const GameEngine &engine,
                          const std::string &mode_name,
                          const std::string &file_path,
                          std::string &error_reason) const
{
    if (file_path.empty())
    {
        error_reason = "Save file path cannot be empty.";
        LogError("Save failed: " + error_reason);
        return false;
    }

    std::ofstream out(file_path);
    if (!out.is_open())
    {
        error_reason = "Cannot open file for writing: " + file_path;
        LogError("Save failed: " + error_reason);
        return false;
    }

    out << kMagicHeader << '\n';
    out << mode_name << '\n';
    out << engine.GetCurrentLevel() << ' '
        << engine.GetPlayerMovesLeft() << ' '
        << (engine.WasAbilityUsedThisTurn() ? 1 : 0) << '\n';

    WriteDifficulty(out, engine.GetDifficultySettings());
    WriteMap(out, engine.GetMap());
    WriteFactories(out, engine.GetFactories());
    WriteActor(out, engine.GetPlayer());

    const auto &enemies = engine.GetEnemies();
    out << enemies.size() << '\n';
    for (const auto &enemy : enemies)
    {
        WriteActor(out, enemy);
    }

    if (!out.good())
    {
        error_reason = "I/O error while writing save file: " + file_path;
        LogError("Save failed: " + error_reason);
        return false;
    }

    LogInfo("Game state saved successfully to '" + file_path + "'.");
    return true;
}

bool GameSerializer::Load(const std::string &file_path,
                          const std::string &expected_mode_name,
                          std::unique_ptr<GameEngine> &target_engine,
                          std::string &error_reason) const
{
    if (file_path.empty())
    {
        error_reason = "Save file path cannot be empty.";
        LogError("Load failed: " + error_reason);
        return false;
    }

    std::ifstream in(file_path);
    if (!in.is_open())
    {
        error_reason = "Save file not found or cannot be opened: " + file_path;
        LogError("Load failed: " + error_reason);
        return false;
    }

    try
    {
        std::string header;
        if (!std::getline(in, header) || header != kMagicHeader)
        {
            throw std::runtime_error("Invalid or unsupported save file header.");
        }

        std::string saved_mode_name;
        if (!std::getline(in, saved_mode_name) || saved_mode_name.empty())
        {
            throw std::runtime_error("Missing game mode metadata in save file.");
        }
        if (!expected_mode_name.empty() && saved_mode_name != expected_mode_name)
        {
            throw std::runtime_error("Save mode '" + saved_mode_name +
                                     "' does not match active mode '" + expected_mode_name + "'.");
        }

        int current_level = 0;
        int player_moves_left = 0;
        int ability_used_flag = 0;
        if (!(in >> current_level >> player_moves_left >> ability_used_flag) ||
            current_level < 1 || player_moves_left < 0 ||
            (ability_used_flag != 0 && ability_used_flag != 1))
        {
            throw std::runtime_error("Corrupted level or turn state in save file.");
        }

        DifficultySettings difficulty = ReadDifficulty(in);
        MapData map = ReadMap(in);
        std::vector<RobotFactory> factories = ReadFactories(in, map);
        RobotActor player = ReadActor(in, false, map);

        if (player.robot.IsDead())
        {
            throw std::runtime_error("Saved player robot is already dead.");
        }

        size_t enemy_count = 0;
        if (!(in >> enemy_count) || enemy_count > 500)
        {
            throw std::runtime_error("Invalid enemy count in save file.");
        }

        std::vector<RobotActor> enemies;
        enemies.reserve(enemy_count);
        for (size_t i = 0; i < enemy_count; ++i)
        {
            RobotActor enemy = ReadActor(in, true, map);
            if (enemy.x == player.x && enemy.y == player.y)
            {
                throw std::runtime_error("Enemy overlaps player position in save file.");
            }
            for (const auto &other : enemies)
            {
                if (other.x == enemy.x && other.y == enemy.y)
                {
                    throw std::runtime_error("Duplicate enemy coordinates in save file.");
                }
            }
            enemies.push_back(std::move(enemy));
        }

        std::string trailing_token;
        if (in >> trailing_token)
        {
            throw std::runtime_error("Unexpected trailing data at end of save file.");
        }

        auto loaded_engine = std::make_unique<GameEngine>(
            std::move(map),
            std::move(player),
            std::move(enemies),
            std::move(factories),
            current_level,
            std::move(difficulty),
            logger_);
        loaded_engine->SetPlayerMovesLeft(player_moves_left);
        loaded_engine->SetAbilityUsedThisTurn(ability_used_flag == 1);
        loaded_engine->SetLastEventMessage("Game loaded from '" + file_path + "'.");

        target_engine = std::move(loaded_engine);
        LogInfo("Game state loaded successfully from '" + file_path + "'.");
        return true;
    }
    catch (const std::exception &ex)
    {
        error_reason = ex.what();
        LogError("Load failed (" + file_path + "): " + error_reason);
        return false;
    }
}

void GameSerializer::WriteDifficulty(std::ostream &out,
                                     const DifficultySettings &difficulty) const
{
    const auto &mods = difficulty.GetActiveModifiers();
    out << static_cast<int>(difficulty.GetDifficultyLevel()) << ' ' << mods.size();
    for (GameModifier mod : mods)
    {
        out << ' ' << static_cast<int>(mod);
    }
    out << '\n';
}

void GameSerializer::WriteMap(std::ostream &out, const MapData &map) const
{
    out << map.GetHeight() << ' ' << map.GetWidth() << '\n';
    for (int y = 0; y < map.GetHeight(); ++y)
    {
        for (int x = 0; x < map.GetWidth(); ++x)
        {
            const Cell &cell = map.GetCell(x, y);
            const auto &statuses = cell.GetStatuses();
            out << (cell.IsPassable() ? 1 : 0) << ' '
                << (cell.IsExplored() ? 1 : 0) << ' '
                << cell.GetMoveCost() << ' '
                << statuses.size();
            for (StatusType st : statuses)
            {
                out << ' ' << static_cast<int>(st);
            }
            out << '\n';
        }
    }
}

void GameSerializer::WriteFactories(std::ostream &out,
                                    const std::vector<RobotFactory> &factories) const
{
    out << factories.size() << '\n';
    for (const auto &factory : factories)
    {
        out << factory.GetTopLeftX() << ' '
            << factory.GetTopLeftY() << ' '
            << factory.GetSpawnInterval() << ' '
            << factory.GetTurnsCounter() << '\n';
    }
}

void GameSerializer::WriteActor(std::ostream &out, const RobotActor &actor) const
{
    const Robot &r = actor.robot;
    out << actor.x << ' ' << actor.y << ' '
        << (r.IsEnemy() ? 1 : 0) << ' '
        << r.GetLevel() << ' '
        << r.GetCurrentHp() << ' '
        << r.GetMaxHp() << ' '
        << r.GetCurrentEnergy() << ' '
        << r.GetMaxEnergy() << ' '
        << r.GetCurrentXp() << ' '
        << r.GetNewLevelXp() << ' '
        << r.GetBaseAttackDmg() << ' '
        << r.GetSpeed() << ' '
        << r.GetVisionRange() << ' '
        << r.GetPendingRankChoices() << '\n';

    const auto &abilities = r.GetAbilities();
    out << abilities.size();
    for (const auto &ab : abilities)
    {
        out << ' ' << static_cast<int>(ab->GetType()) << ' ' << ab->GetLevel();
    }
    out << '\n';

    const auto &statuses = r.GetStatuses();
    out << statuses.size();
    for (const auto &st : statuses)
    {
        out << ' ' << static_cast<int>(st->GetType())
            << ' ' << st->GetRemainingTurns()
            << ' ' << st->GetValue();
    }
    out << '\n';

    if (!r.IsEnemy() && r.GetInventory() != nullptr)
    {
        const auto &items = r.GetInventory()->GetItems();
        out << items.size();
        for (const auto &item : items)
        {
            out << ' ' << static_cast<int>(item->GetType());
        }
        out << '\n';
    }
    else
    {
        out << 0 << '\n';
    }
}

DifficultySettings GameSerializer::ReadDifficulty(std::istream &in) const
{
    int level_raw = 0;
    size_t mod_count = 0;
    if (!(in >> level_raw >> mod_count) ||
        level_raw < static_cast<int>(DifficultyLevel::kEasy) ||
        level_raw > static_cast<int>(DifficultyLevel::kHard) ||
        mod_count > 4)
    {
        throw std::runtime_error("Invalid difficulty settings in save file.");
    }

    DifficultySettings settings(static_cast<DifficultyLevel>(level_raw));
    std::vector<GameModifier> mods;
    mods.reserve(mod_count);
    for (size_t i = 0; i < mod_count; ++i)
    {
        int mod_raw = 0;
        if (!(in >> mod_raw) ||
            mod_raw < static_cast<int>(GameModifier::kSingleAbilityPerTurn) ||
            mod_raw > static_cast<int>(GameModifier::kNoAbilityUpgrades))
        {
            throw std::runtime_error("Invalid game modifier value in save file.");
        }
        mods.push_back(static_cast<GameModifier>(mod_raw));
    }
    settings.SetModifiers(mods);
    return settings;
}

MapData GameSerializer::ReadMap(std::istream &in) const
{
    int height = 0;
    int width = 0;
    if (!(in >> height >> width))
    {
        throw std::runtime_error("Invalid map dimensions in save file.");
    }

    MapData map(height, width);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            int passable_flag = 0;
            int explored_flag = 0;
            int move_cost = 0;
            size_t status_count = 0;
            if (!(in >> passable_flag >> explored_flag >> move_cost >> status_count) ||
                (passable_flag != 0 && passable_flag != 1) ||
                (explored_flag != 0 && explored_flag != 1) ||
                move_cost <= 0 ||
                status_count > static_cast<size_t>(Cell::kMaxStatuses))
            {
                throw std::runtime_error("Corrupted cell data in save file.");
            }

            Cell &cell = map.GetCell(x, y);
            cell.SetPassable(passable_flag == 1);
            cell.SetExplored(explored_flag == 1);
            cell.SetMoveCost(move_cost);

            for (size_t s = 0; s < status_count; ++s)
            {
                int st_raw = 0;
                if (!(in >> st_raw) ||
                    st_raw < static_cast<int>(StatusType::kSlow) ||
                    st_raw > static_cast<int>(StatusType::kItemDrop))
                {
                    throw std::runtime_error("Invalid cell status type in save file.");
                }
                cell.AddStatus(static_cast<StatusType>(st_raw));
            }
        }
    }
    return map;
}

std::vector<RobotFactory> GameSerializer::ReadFactories(std::istream &in,
                                                        const MapData &map) const
{
    size_t count = 0;
    if (!(in >> count) || count > 100)
    {
        throw std::runtime_error("Invalid factories count in save file.");
    }

    std::vector<RobotFactory> factories;
    factories.reserve(count);
    for (size_t i = 0; i < count; ++i)
    {
        int x = 0;
        int y = 0;
        int interval = 0;
        int counter = 0;
        if (!(in >> x >> y >> interval >> counter))
        {
            throw std::runtime_error("Corrupted factory entry in save file.");
        }
        if (!map.IsInBounds(x, y) ||
            !map.IsInBounds(x + RobotFactory::kFactorySize - 1,
                            y + RobotFactory::kFactorySize - 1))
        {
            throw std::runtime_error("Factory position out of map bounds in save file.");
        }
        RobotFactory factory(x, y, interval);
        factory.SetTurnsCounter(counter);
        factories.push_back(factory);
    }
    return factories;
}

RobotActor GameSerializer::ReadActor(std::istream &in,
                                     bool expected_is_enemy,
                                     const MapData &map) const
{
    int x = 0;
    int y = 0;
    int is_enemy_flag = 0;
    int level = 0;
    int current_hp = 0;
    int max_hp = 0;
    int current_energy = 0;
    int max_energy = 0;
    int current_xp = 0;
    int new_lvl_xp = 0;
    int base_attack = 0;
    int speed = 0;
    int vision_range = 0;
    int pending_choices = 0;

    if (!(in >> x >> y >> is_enemy_flag >> level >> current_hp >> max_hp >>
          current_energy >> max_energy >> current_xp >> new_lvl_xp >>
          base_attack >> speed >> vision_range >> pending_choices))
    {
        throw std::runtime_error("Corrupted robot record in save file.");
    }

    if ((is_enemy_flag == 1) != expected_is_enemy)
    {
        throw std::runtime_error("Mismatched robot faction flag in save file.");
    }
    if (!map.IsInBounds(x, y) || !map.IsCellPassable(x, y))
    {
        throw std::runtime_error("Robot placed out of bounds or on impassable cell in save file.");
    }

    Robot robot(expected_is_enemy);
    robot.RestoreState(level,
                       current_hp,
                       max_hp,
                       current_energy,
                       max_energy,
                       current_xp,
                       new_lvl_xp,
                       base_attack,
                       speed,
                       vision_range,
                       pending_choices);

    size_t ability_count = 0;
    if (!(in >> ability_count) || ability_count > 10)
    {
        throw std::runtime_error("Invalid ability count in save file.");
    }
    AbilityFactory ability_factory;
    for (size_t i = 0; i < ability_count; ++i)
    {
        int ab_raw = 0;
        int ab_level = 0;
        if (!(in >> ab_raw >> ab_level) ||
            ab_raw < static_cast<int>(AbilityType::kAreaStrike) ||
            ab_raw > static_cast<int>(AbilityType::kTeleport) ||
            ab_level < 1 || ab_level > 50)
        {
            throw std::runtime_error("Invalid ability record in save file.");
        }
        robot.AddAbility(ability_factory.CreateAbility(
            static_cast<AbilityType>(ab_raw), ab_level));
    }

    size_t status_count = 0;
    if (!(in >> status_count) || status_count > 20)
    {
        throw std::runtime_error("Invalid status count in save file.");
    }
    StatusFactory status_factory;
    for (size_t i = 0; i < status_count; ++i)
    {
        int st_raw = 0;
        int rem_turns = 0;
        int value = 0;
        if (!(in >> st_raw >> rem_turns >> value) ||
            st_raw < static_cast<int>(StatusType::kSlow) ||
            st_raw > static_cast<int>(StatusType::kItemDrop))
        {
            throw std::runtime_error("Invalid status record in save file.");
        }
        StatusType st_type = static_cast<StatusType>(st_raw);
        if (st_type == StatusType::kOverload && rem_turns <= 0)
        {
            continue;
        }
        if (st_type == StatusType::kItemDrop)
        {
            continue;
        }
        robot.ApplyStatus(status_factory.CreateStatusFromState(st_type, rem_turns, value));
    }

    size_t item_count = 0;
    if (!(in >> item_count) || item_count > Inventory::kDefaultMaxCapacity)
    {
        throw std::runtime_error("Invalid inventory item count in save file.");
    }
    ItemFactory item_factory;
    for (size_t i = 0; i < item_count; ++i)
    {
        int item_raw = 0;
        if (!(in >> item_raw) ||
            item_raw < static_cast<int>(ItemType::kHealthPotion) ||
            item_raw > static_cast<int>(ItemType::kAttackBooster))
        {
            throw std::runtime_error("Invalid inventory item type in save file.");
        }
        if (!expected_is_enemy && robot.GetMutableInventory() != nullptr)
        {
            robot.GetMutableInventory()->AddItem(
                item_factory.CreateItem(static_cast<ItemType>(item_raw)));
        }
    }

    return RobotActor{std::move(robot), x, y};
}
