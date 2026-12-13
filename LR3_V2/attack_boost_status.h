#pragma once
#include "status.h"

class AttackBoostStatus : public IStatus
{
public:
    static constexpr int kDefaultBonusDamage = 25;
    static constexpr int kDefaultDurationTurns = 2;

    explicit AttackBoostStatus(int bonus_damage = kDefaultBonusDamage,
                               int duration_turns = kDefaultDurationTurns);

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
    int bonus_damage_;
    int remaining_turns_;
};
