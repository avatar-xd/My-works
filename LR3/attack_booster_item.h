#pragma once
#include "item.h"

class AttackBoosterItem : public IItem
{
public:
    static constexpr int kDefaultBonusDamage = 25;
    static constexpr int kDefaultDurationTurns = 2;

    explicit AttackBoosterItem(int bonus_damage = kDefaultBonusDamage,
                               int duration_turns = kDefaultDurationTurns);

    ItemType GetType() const override;
    std::string GetName() const override;
    void Use(Robot &target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int bonus_damage_;
    int duration_turns_;
};
