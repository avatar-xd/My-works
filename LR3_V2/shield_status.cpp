#include "shield_status.h"
#include <algorithm>
#include <stdexcept>

ShieldStatus::ShieldStatus(int capacity) : capacity_(capacity)
{
    if (capacity <= 0)
    {
        throw std::invalid_argument("Shield capacity must be positive!");
    }
}

StatusType ShieldStatus::GetType() const
{
    return StatusType::kShield;
}

void ShieldStatus::OnTurnEnd(Robot & /*target*/) {}

void ShieldStatus::ModifyIncomingDamage(int &damage)
{
    if (damage <= 0 || capacity_ <= 0)
    {
        return;
    }

    int absorbed = std::min(capacity_, damage);
    capacity_ -= absorbed;
    damage -= absorbed;
}

bool ShieldStatus::CanMove() const
{
    return true;
}

bool ShieldStatus::TryConsumeAbilityBlock()
{
    return false;
}

void ShieldStatus::Merge(const IStatus &other)
{
    if (other.GetType() != StatusType::kShield)
    {
        return;
    }
    capacity_ += other.GetValue();
}

bool ShieldStatus::IsExpired() const
{
    return capacity_ <= 0;
}

int ShieldStatus::GetRemainingTurns() const
{
    return 0;
}

int ShieldStatus::GetValue() const
{
    return capacity_;
}

std::unique_ptr<IStatus> ShieldStatus::Clone() const
{
    return std::make_unique<ShieldStatus>(*this);
}

void ShieldStatus::OnApply(Robot & /*target*/) {}
int ShieldStatus::GetAttackBonus() const { return 0; }

int ShieldStatus::GetCapacity() const
{
    return capacity_;
}
