#pragma once
#include "status.h"

class OverloadStatus : public IStatus
{
public:
    OverloadStatus() = default;

    StatusType GetType() const override;
    void OnTurnEnd(Robot &target) override;
    void ModifyIncomingDamage(int &damage) override;
    bool CanMove() const override;
    bool TryConsumeAbilityBlock() override;
    void Merge(const IStatus &other) override;
    bool IsExpired() const override;
    int GetRemainingTurns() const override;
    int GetValue() const override;
    std::unique_ptr<IStatus> Clone() const override;
    void OnApply(Robot &target) override;
    int GetAttackBonus() const override;

private:
    bool is_consumed_ = false;
};
