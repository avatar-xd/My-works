#include "burn_status.h"
#include <stdexcept>
#include "robot.h"

BurnStatus::BurnStatus(int duration_turns, int damage_per_turn)
    : remaining_turns_(duration_turns),
      damage_per_turn_(damage_per_turn)
{
    if (duration_turns <= 0)
    {
        throw std::invalid_argument("Burn duration must be positive!");
    }
    if (damage_per_turn <= 0)
    {
        throw std::invalid_argument("Burn damage must be positive!");
    }
}

StatusType BurnStatus::GetType() const
{
    return StatusType::kBurn;
}

void BurnStatus::OnTurnEnd(Robot &target)
{
    if (remaining_turns_ > 0)
    {
        target.TakeDirectDamage(damage_per_turn_);
        --remaining_turns_;
    }
}

void BurnStatus::ModifyIncomingDamage(int & /*damage*/) {}

bool BurnStatus::CanMove() const
{
    return true;
}

bool BurnStatus::TryConsumeAbilityBlock()
{
    return false;
}

void BurnStatus::Merge(const IStatus &other)
{
    if (other.GetType() != StatusType::kBurn)
    {
        return;
    }
    remaining_turns_ += other.GetRemainingTurns();
}

bool BurnStatus::IsExpired() const
{
    return remaining_turns_ <= 0;
}

int BurnStatus::GetRemainingTurns() const
{
    return remaining_turns_;
}

int BurnStatus::GetValue() const
{
    return damage_per_turn_;
}

std::unique_ptr<IStatus> BurnStatus::Clone() const
{
    return std::make_unique<BurnStatus>(*this);
}

void BurnStatus::OnApply(Robot & /*target*/) {}
int BurnStatus::GetAttackBonus() const { return 0; }
