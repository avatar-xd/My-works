#include "teleport_ability.h"
#include <algorithm>
#include "map_data.h"
#include "robot_actor.h"

AbilityType TeleportAbility::GetType() const
{
    return AbilityType::kTeleport;
}

std::string TeleportAbility::GetName() const
{
    return "Teleport (R: " + std::to_string(range_) +
           ", E: " + std::to_string(energy_cost_) + ")";
}

int TeleportAbility::GetEnergyCost() const
{
    return energy_cost_;
}

int TeleportAbility::GetRange() const
{
    return range_;
}

int TeleportAbility::GetLevel() const
{
    return level_;
}

bool TeleportAbility::RequiresTarget() const
{
    return true;
}

bool TeleportAbility::Execute(AbilityContext &context)
{
    int tx = context.target_x;
    int ty = context.target_y;

    if (tx == context.caster.x && ty == context.caster.y)
    {
        return false;
    }

    int dx = tx - context.caster.x;
    int dy = ty - context.caster.y;
    if ((dx * dx + dy * dy) > (range_ * range_))
    {
        return false;
    }

    if (!context.map.IsInBounds(tx, ty) || !context.map.IsCellPassable(tx, ty))
    {
        return false;
    }

    if (context.player.x == tx && context.player.y == ty)
    {
        return false;
    }

    for (const auto &enemy : context.enemies)
    {
        if (!enemy.robot.IsDead() && enemy.x == tx && enemy.y == ty)
        {
            return false;
        }
    }

    context.caster.x = tx;
    context.caster.y = ty;
    return true;
}

void TeleportAbility::Upgrade()
{
    ++level_;
    energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kEnergyCostReductionStep);
}

std::unique_ptr<IAbility> TeleportAbility::Clone() const
{
    return std::make_unique<TeleportAbility>(*this);
}
