#pragma once
#include "status.h"

class ItemDropStatus : public IStatus
{
public:
    ItemDropStatus() = default;

    StatusType GetType() const override;
    void OnApply(Robot &target) override;
    void OnTurnEnd(Robot &target) override;
    void ModifyIncomingDamage(int &damage) override;
    int GetAttackBonus() const override;
    bool CanMove() const override;
    bool TryConsumeAbilityBlock() override;
    void Merge(const IStatus &other) override;
    bool IsExpired() const override;
    int GetRemainingTurns() const override;
    int GetValue() const override;
    std::unique_ptr<IStatus> Clone() const override;

private:
    bool is_processed_ = false;
};
