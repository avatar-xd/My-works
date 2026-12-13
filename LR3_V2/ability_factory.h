#pragma once
#include <memory>
#include <vector>
#include "ability.h"
#include "ability_type.h"

class AbilityFactory
{
public:
    AbilityFactory() = default;

    std::unique_ptr<IAbility> CreateAbility(AbilityType type) const;
    std::unique_ptr<IAbility> CreateAbility(AbilityType type, int level) const;
    std::vector<AbilityType> GetAllAbilityTypes() const;
};
