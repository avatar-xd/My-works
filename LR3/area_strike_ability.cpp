#include "area_strike_ability.h"
#include <cmath>
#include <memory>
#include "overload_status.h"
#include "robot_actor.h"

AbilityType AreaStrikeAbility::GetType() const
{
    return AbilityType::kAreaStrike;
}

std::string AreaStrikeAbility::GetName() const
{
    return "Area Strike (Dmg: " + std::to_string(damage_) +
           ", R: " + std::to_string(radius_) +
           ", E: " + std::to_string(energy_cost_) + ")";
}

int AreaStrikeAbility::GetEnergyCost() const
{
    return energy_cost_;
}

int AreaStrikeAbility::GetRange() const
{
    return radius_;
}

int AreaStrikeAbility::GetLevel() const
{
    return level_;
}

bool AreaStrikeAbility::RequiresTarget() const
{
    return false;
}

bool AreaStrikeAbility::IsInRadius(int center_x, int center_y, int x, int y) const
{
    if (center_x == x && center_y == y)
    {
        return false;
    }
    int dx = std::abs(center_x - x);
    int dy = std::abs(center_y - y);
    return std::max(dx, dy) <= radius_;
}

bool AreaStrikeAbility::Execute(AbilityContext &context)
{
    if (&context.caster != &context.player &&
        !context.player.robot.IsDead() &&
        IsInRadius(context.caster.x, context.caster.y, context.player.x, context.player.y))
    {
        context.player.robot.TakeDamage(damage_);
        context.player.robot.ApplyStatus(std::make_unique<OverloadStatus>());
    }

    for (auto &enemy : context.enemies)
    {
        if (&context.caster == &enemy || enemy.robot.IsDead())
        {
            continue;
        }
        if (IsInRadius(context.caster.x, context.caster.y, enemy.x, enemy.y))
        {
            enemy.robot.TakeDamage(damage_);
            enemy.robot.ApplyStatus(std::make_unique<OverloadStatus>());
        }
    }

    return true;
}

void AreaStrikeAbility::Upgrade()
{
    ++level_;
    radius_ += kRadiusUpgradeStep;
}

std::unique_ptr<IAbility> AreaStrikeAbility::Clone() const
{
    return std::make_unique<AreaStrikeAbility>(*this);
}
