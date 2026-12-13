#pragma once
#include "status.h"

class SlowStatus : public IStatus
{
public:
	explicit SlowStatus(int duration_turns = 1);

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
};
