#pragma once
#include "ability.h"

class RangedStrikeAbility : public IAbility
{
public:
    static constexpr int kDefaultEnergyCost = 25;
    static constexpr int kDefaultRange = 3;
    static constexpr int kDefaultDamage = 40;
    static constexpr int kDamageUpgradeStep = 15;
    static constexpr int kBurnDurationTurns = 3;

    RangedStrikeAbility() = default;

    AbilityType GetType() const override;
    std::string GetName() const override;
    int GetEnergyCost() const override;
    int GetRange() const override;
    int GetLevel() const override;
    bool RequiresTarget() const override;
    bool Execute(AbilityContext &context) override;
    void Upgrade() override;
    std::unique_ptr<IAbility> Clone() const override;

private:
    int level_ = 1;
    int energy_cost_ = kDefaultEnergyCost;
    int range_ = kDefaultRange;
    int damage_ = kDefaultDamage;
};
