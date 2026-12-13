#include "attack_booster_item.h"
#include <memory>
#include <stdexcept>
#include "attack_boost_status.h"
#include "robot.h"

AttackBoosterItem::AttackBoosterItem(int bonus_damage, int duration_turns)
    : bonus_damage_(bonus_damage),
      duration_turns_(duration_turns)
{
    if (bonus_damage <= 0 || duration_turns <= 0)
    {
        throw std::invalid_argument("Attack booster parameters must be positive!");
    }
}

ItemType AttackBoosterItem::GetType() const
{
    return ItemType::kAttackBooster;
}

std::string AttackBoosterItem::GetName() const
{
    return "Overclock Module (+" + std::to_string(bonus_damage_) +
           " DMG, " + std::to_string(duration_turns_) + " turns)";
}

void AttackBoosterItem::Use(Robot &target)
{
    target.ApplyStatus(std::make_unique<AttackBoostStatus>(bonus_damage_, duration_turns_));
}

std::unique_ptr<IItem> AttackBoosterItem::Clone() const
{
    return std::make_unique<AttackBoosterItem>(*this);
}
