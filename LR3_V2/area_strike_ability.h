#pragma once
#include "ability.h"

class AreaStrikeAbility : public IAbility
{
public:
    static constexpr int kDefaultEnergyCost = 30;
    static constexpr int kDefaultRadius = 1;
    static constexpr int kDefaultDamage = 35;
    static constexpr int kRadiusUpgradeStep = 1;

    AreaStrikeAbility() = default;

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
    int radius_ = kDefaultRadius;
    int damage_ = kDefaultDamage;

    bool IsInRadius(int center_x, int center_y, int x, int y) const;
};
