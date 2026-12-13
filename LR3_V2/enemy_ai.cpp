#include "enemy_ai.h"
#include <cmath>

void EnemyAi::ProcessTurn(GameEngine &engine) const
{
    auto &enemies = engine.GetMutableEnemies();
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i].robot.IsDead())
        {
            ProcessSingleEnemy(engine, enemies[i]);
        }
    }
}

void EnemyAi::ProcessSingleEnemy(GameEngine &engine, RobotActor &enemy) const
{
    TryUseEnemyAbilities(engine, enemy);

    if (!enemy.robot.CanMove())
    {
        return;
    }

    auto &player = engine.GetMutablePlayer();
    const auto &map = engine.GetMap();

    int moves_left = enemy.robot.GetSpeed();
    while (moves_left > 0)
    {
        int dist_x = player.x - enemy.x;
        int dist_y = player.y - enemy.y;

        if (std::abs(dist_x) + std::abs(dist_y) == 1)
        {
            enemy.robot.Interact(player.robot);
            break;
        }

        int next_x = enemy.x;
        int next_y = enemy.y;

        if (std::abs(dist_x) >= std::abs(dist_y) && dist_x != 0)
        {
            next_x += (dist_x > 0 ? 1 : -1);
        }
        else if (dist_y != 0)
        {
            next_y += (dist_y > 0 ? 1 : -1);
        }

        int cost = map.GetCellCost(next_x, next_y);
        if (cost > moves_left || !map.IsCellPassable(next_x, next_y) ||
            engine.IsOccupiedByEnemy(next_x, next_y) ||
            (next_x == player.x && next_y == player.y))
        {
            break;
        }

        enemy.x = next_x;
        enemy.y = next_y;
        moves_left -= cost;
        engine.ApplyCellStatuses(enemy);

        if (!enemy.robot.CanMove())
        {
            break;
        }
    }
}

void EnemyAi::TryUseEnemyAbilities(GameEngine &engine, RobotActor &enemy) const
{
    const auto &abilities = enemy.robot.GetAbilities();
    for (size_t i = 0; i < abilities.size(); ++i)
    {
        if (enemy.robot.GetCurrentEnergy() < abilities[i]->GetEnergyCost())
        {
            continue;
        }

        if (abilities[i]->GetType() == AbilityType::kHeal)
        {
            double hp_ratio = static_cast<double>(enemy.robot.GetCurrentHp()) /
                              enemy.robot.GetMaxHp();
            if (hp_ratio <= kHealHpThresholdRatio)
            {
                engine.UseActorAbility(enemy, i, enemy.x, enemy.y);
            }
        }
        else if (abilities[i]->GetType() == AbilityType::kTeleport)
        {
            TryUseTeleportTowardPlayer(engine, enemy, i);
        }
    }
}

bool EnemyAi::TryUseTeleportTowardPlayer(GameEngine &engine,
                                         RobotActor &enemy,
                                         size_t ability_index) const
{
    const auto &player = engine.GetPlayer();
    int current_dist = std::abs(player.x - enemy.x) + std::abs(player.y - enemy.y);
    if (current_dist <= 2)
    {
        return false;
    }

    int range = enemy.robot.GetAbilities()[ability_index]->GetRange();
    int best_x = enemy.x;
    int best_y = enemy.y;
    int best_dist = current_dist;

    for (int y = enemy.y - range; y <= enemy.y + range; ++y)
    {
        for (int x = enemy.x - range; x <= enemy.x + range; ++x)
        {
            int dist_to_player = std::abs(player.x - x) + std::abs(player.y - y);
            if (dist_to_player < best_dist && dist_to_player >= 1)
            {
                if (engine.UseActorAbility(enemy, ability_index, x, y))
                {
                    return true;
                }
            }
        }
    }

    return false;
}
