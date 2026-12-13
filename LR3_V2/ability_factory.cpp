#include "ability_factory.h"
#include <stdexcept>
#include "area_strike_ability.h"
#include "heal_ability.h"
#include "ranged_strike_ability.h"
#include "teleport_ability.h"

std::unique_ptr<IAbility> AbilityFactory::CreateAbility(AbilityType type) const
{
    switch (type)
    {
    case AbilityType::kAreaStrike:
        return std::make_unique<AreaStrikeAbility>();
    case AbilityType::kRangedStrike:
        return std::make_unique<RangedStrikeAbility>();
    case AbilityType::kHeal:
        return std::make_unique<HealAbility>();
    case AbilityType::kTeleport:
        return std::make_unique<TeleportAbility>();
    default:
        throw std::invalid_argument("Unknown ability type!");
    }
}

std::unique_ptr<IAbility> AbilityFactory::CreateAbility(AbilityType type, int level) const
{
    if (level < 1)
    {
        throw std::invalid_argument("Ability level must be at least 1!");
    }
    auto ability = CreateAbility(type);
    for (int i = 1; i < level; ++i)
    {
        ability->Upgrade();
    }
    return ability;
}

std::vector<AbilityType> AbilityFactory::GetAllAbilityTypes() const
{
    return {
        AbilityType::kAreaStrike,
        AbilityType::kRangedStrike,
        AbilityType::kHeal,
        AbilityType::kTeleport};
}
