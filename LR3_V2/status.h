#pragma once
#include <memory>
#include "status_type.h"

class Robot;

class IStatus
{
public:
	virtual ~IStatus() = default;

	virtual StatusType GetType() const = 0;
	virtual void OnApply(Robot &target) = 0;
	virtual void OnTurnEnd(Robot &target) = 0;
	virtual void ModifyIncomingDamage(int &damage) = 0;
	virtual int GetAttackBonus() const = 0;
	virtual bool CanMove() const = 0;
	virtual bool TryConsumeAbilityBlock() = 0;
	virtual void Merge(const IStatus &other) = 0;
	virtual bool IsExpired() const = 0;
	virtual int GetRemainingTurns() const = 0;
	virtual int GetValue() const = 0;
	virtual std::unique_ptr<IStatus> Clone() const = 0;
};
