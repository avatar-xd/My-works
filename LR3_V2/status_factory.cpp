#include "status_factory.h"
#include <stdexcept>
#include "attack_boost_status.h"
#include "burn_status.h"
#include "item_drop_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"

std::unique_ptr<IStatus> StatusFactory::CreateStatus(StatusType type) const
{
    switch (type)
    {
    case StatusType::kSlow:
        return std::make_unique<SlowStatus>(kDefaultSlowTurns);
    case StatusType::kOverload:
        return std::make_unique<OverloadStatus>();
    case StatusType::kBurn:
        return std::make_unique<BurnStatus>(kDefaultBurnTurns, kDefaultBurnDamage);
    case StatusType::kShield:
        return std::make_unique<ShieldStatus>(kDefaultShieldCapacity);
    case StatusType::kAttackBoost:
        return std::make_unique<AttackBoostStatus>();
    case StatusType::kItemDrop:
        return std::make_unique<ItemDropStatus>();
    default:
        throw std::invalid_argument("Unknown status type!");
    }
}

std::unique_ptr<IStatus> StatusFactory::CreateStatusFromState(StatusType type,
                                                              int remaining_turns,
                                                              int value) const
{
    switch (type)
    {
    case StatusType::kSlow:
        return std::make_unique<SlowStatus>(remaining_turns);
    case StatusType::kOverload:
        return std::make_unique<OverloadStatus>();
    case StatusType::kBurn:
        return std::make_unique<BurnStatus>(remaining_turns,
                                            value > 0 ? value : kDefaultBurnDamage);
    case StatusType::kShield:
        return std::make_unique<ShieldStatus>(value);
    case StatusType::kAttackBoost:
        return std::make_unique<AttackBoostStatus>(
            value > 0 ? value : AttackBoostStatus::kDefaultBonusDamage,
            remaining_turns);
    case StatusType::kItemDrop:
        return std::make_unique<ItemDropStatus>();
    default:
        throw std::invalid_argument("Unknown status type in saved state!");
    }
}
