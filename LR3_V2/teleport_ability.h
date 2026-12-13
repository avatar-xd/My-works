#pragma once
#include "ability.h"

class TeleportAbility : public IAbility
{
public:
    static constexpr int kDefaultEnergyCost = 35;
    static constexpr int kDefaultRange = 5;
    static constexpr int kEnergyCostReductionStep = 5;
    static constexpr int kMinEnergyCost = 10;

    TeleportAbility() = default;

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
};
