#include "heal_ability.h"
#include <memory>
#include "shield_status.h"
#include "robot_actor.h"

AbilityType HealAbility::GetType() const
{
    return AbilityType::kHeal;
}

std::string HealAbility::GetName() const
{
    return "Heal (HP: +" + std::to_string(heal_amount_) +
           ", E: " + std::to_string(energy_cost_) + ")";
}

int HealAbility::GetEnergyCost() const
{
    return energy_cost_;
}

int HealAbility::GetRange() const
{
    return 0;
}

int HealAbility::GetLevel() const
{
    return level_;
}

bool HealAbility::RequiresTarget() const
{
    return false;
}

bool HealAbility::Execute(AbilityContext &context)
{
    Robot &caster_robot = context.caster.robot;
    int missing_hp = caster_robot.GetMaxHp() - caster_robot.GetCurrentHp();
    int overflow = heal_amount_ - missing_hp;

    caster_robot.AddHp(heal_amount_);

    if (overflow > 0)
    {
        caster_robot.ApplyStatus(std::make_unique<ShieldStatus>(overflow));
    }

    return true;
}

void HealAbility::Upgrade()
{
    ++level_;
    heal_amount_ += kHealUpgradeStep;
}

std::unique_ptr<IAbility> HealAbility::Clone() const
{
    return std::make_unique<HealAbility>(*this);
}
