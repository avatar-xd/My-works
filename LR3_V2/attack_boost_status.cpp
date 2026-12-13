#include "attack_boost_status.h"
#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int bonus_damage, int duration_turns)
    : bonus_damage_(bonus_damage),
      remaining_turns_(duration_turns)
{
    if (bonus_damage <= 0)
    {
        throw std::invalid_argument("Attack boost damage must be positive!");
    }
    if (duration_turns <= 0)
    {
        throw std::invalid_argument("Attack boost duration must be positive!");
    }
}

StatusType AttackBoostStatus::GetType() const
{
    return StatusType::kAttackBoost;
}

void AttackBoostStatus::OnApply(Robot & /*target*/) {}

void AttackBoostStatus::OnTurnEnd(Robot & /*target*/)
{
    if (remaining_turns_ > 0)
    {
        --remaining_turns_;
    }
}

void AttackBoostStatus::ModifyIncomingDamage(int & /*damage*/) {}

int AttackBoostStatus::GetAttackBonus() const
{
    return remaining_turns_ > 0 ? bonus_damage_ : 0;
}

bool AttackBoostStatus::CanMove() const
{
    return true;
}

bool AttackBoostStatus::TryConsumeAbilityBlock()
{
    return false;
}

void AttackBoostStatus::Merge(const IStatus &other)
{
    if (other.GetType() != StatusType::kAttackBoost)
    {
        return;
    }
    remaining_turns_ += other.GetRemainingTurns();
}

bool AttackBoostStatus::IsExpired() const
{
    return remaining_turns_ <= 0;
}

int AttackBoostStatus::GetRemainingTurns() const
{
    return remaining_turns_;
}

int AttackBoostStatus::GetValue() const
{
    return bonus_damage_;
}

std::unique_ptr<IStatus> AttackBoostStatus::Clone() const
{
    return std::make_unique<AttackBoostStatus>(*this);
}
