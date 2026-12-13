#include "ranged_strike_ability.h"
#include <cmath>
#include <memory>
#include "burn_status.h"
#include "robot_actor.h"

AbilityType RangedStrikeAbility::GetType() const
{
    return AbilityType::kRangedStrike;
}

std::string RangedStrikeAbility::GetName() const
{
    return "Ranged Strike (Dmg: " + std::to_string(damage_) +
           ", R: " + std::to_string(range_) +
           ", E: " + std::to_string(energy_cost_) + ")";
}

int RangedStrikeAbility::GetEnergyCost() const
{
    return energy_cost_;
}

int RangedStrikeAbility::GetRange() const
{
    return range_;
}

int RangedStrikeAbility::GetLevel() const
{
    return level_;
}

bool RangedStrikeAbility::RequiresTarget() const
{
    return true;
}

bool RangedStrikeAbility::Execute(AbilityContext &context)
{
    if (context.target_x == context.caster.x && context.target_y == context.caster.y)
    {
        return false;
    }

    int dx = context.target_x - context.caster.x;
    int dy = context.target_y - context.caster.y;
    if ((dx * dx + dy * dy) > (range_ * range_))
    {
        return false;
    }

    if (&context.caster != &context.player &&
        !context.player.robot.IsDead() &&
        context.player.x == context.target_x &&
        context.player.y == context.target_y)
    {
        context.player.robot.TakeDamage(damage_);
        context.player.robot.ApplyStatus(std::make_unique<BurnStatus>(kBurnDurationTurns));
        return true;
    }

    for (auto &enemy : context.enemies)
    {
        if (&context.caster != &enemy &&
            !enemy.robot.IsDead() &&
            enemy.x == context.target_x &&
            enemy.y == context.target_y)
        {
            enemy.robot.TakeDamage(damage_);
            enemy.robot.ApplyStatus(std::make_unique<BurnStatus>(kBurnDurationTurns));
            return true;
        }
    }

    return false;
}

void RangedStrikeAbility::Upgrade()
{
    ++level_;
    damage_ += kDamageUpgradeStep;
}

std::unique_ptr<IAbility> RangedStrikeAbility::Clone() const
{
    return std::make_unique<RangedStrikeAbility>(*this);
}
