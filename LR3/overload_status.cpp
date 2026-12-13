#include "overload_status.h"

StatusType OverloadStatus::GetType() const
{
    return StatusType::kOverload;
}

void OverloadStatus::OnTurnEnd(Robot & /*target*/) {}
void OverloadStatus::ModifyIncomingDamage(int & /*damage*/) {}

bool OverloadStatus::CanMove() const
{
    return true;
}

bool OverloadStatus::TryConsumeAbilityBlock()
{
    if (!is_consumed_)
    {
        is_consumed_ = true;
        return true;
    }
    return false;
}

void OverloadStatus::Merge(const IStatus & /*other*/)
{
    is_consumed_ = false;
}

bool OverloadStatus::IsExpired() const
{
    return is_consumed_;
}

int OverloadStatus::GetRemainingTurns() const
{
    return is_consumed_ ? 0 : 1;
}

int OverloadStatus::GetValue() const
{
    return 0;
}

std::unique_ptr<IStatus> OverloadStatus::Clone() const
{
    return std::make_unique<OverloadStatus>(*this);
}

void OverloadStatus::OnApply(Robot & /*target*/) {}
int OverloadStatus::GetAttackBonus() const { return 0; }
