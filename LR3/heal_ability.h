#pragma once
#include "ability.h"

class HealAbility : public IAbility
{
public:
    static constexpr int kDefaultEnergyCost = 30;
    static constexpr int kDefaultHealAmount = 35;
    static constexpr int kHealUpgradeStep = 15;

    HealAbility() = default;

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
    int heal_amount_ = kDefaultHealAmount;
};
