#pragma once
#include "status.h"

class ShieldStatus : public IStatus
{
public:
    static constexpr int kDefaultShieldCapacity = 30;

    explicit ShieldStatus(int capacity = kDefaultShieldCapacity);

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

    int GetCapacity() const;

private:
    int capacity_;
};
