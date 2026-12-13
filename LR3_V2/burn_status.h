#pragma once
#include "status.h"

class BurnStatus : public IStatus
{
public:
    static constexpr int kDefaultDamagePerTurn = 10;

    explicit BurnStatus(int duration_turns, int damage_per_turn = kDefaultDamagePerTurn);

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
    int remaining_turns_;
    int damage_per_turn_;
};
