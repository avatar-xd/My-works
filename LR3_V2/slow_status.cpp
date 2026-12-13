#include "slow_status.h"
#include <stdexcept>

SlowStatus::SlowStatus(int duration_turns) : remaining_turns_(duration_turns)
{
    if (duration_turns <= 0)
    {
        throw std::invalid_argument("Slow duration must be positive!");
    }
}

StatusType SlowStatus::GetType() const
{
    return StatusType::kSlow;
}

void SlowStatus::OnTurnEnd(Robot & /*target*/)
{
    if (remaining_turns_ > 0)
    {
        --remaining_turns_;
    }
}

void SlowStatus::ModifyIncomingDamage(int & /*damage*/) {}

bool SlowStatus::CanMove() const
{
    return remaining_turns_ <= 0;
}

bool SlowStatus::TryConsumeAbilityBlock()
{
    return false;
}

void SlowStatus::Merge(const IStatus &other)
{
    if (other.GetType() != StatusType::kSlow)
    {
        return;
    }
    remaining_turns_ += other.GetRemainingTurns();
}

bool SlowStatus::IsExpired() const
{
    return remaining_turns_ <= 0;
}

int SlowStatus::GetRemainingTurns() const
{
    return remaining_turns_;
}

int SlowStatus::GetValue() const
{
    return 0;
}

std::unique_ptr<IStatus> SlowStatus::Clone() const
{
    return std::make_unique<SlowStatus>(*this);
}

void SlowStatus::OnApply(Robot & /*target*/) {}
int SlowStatus::GetAttackBonus() const { return 0; }
