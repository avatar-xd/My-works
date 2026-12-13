#pragma once
#include <memory>
#include <string>
#include "ability_context.h"
#include "ability_type.h"

class IAbility
{
public:
    virtual ~IAbility() = default;

    virtual AbilityType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual int GetEnergyCost() const = 0;
    virtual int GetRange() const = 0;
    virtual int GetLevel() const = 0;
    virtual bool RequiresTarget() const = 0;
    virtual bool Execute(AbilityContext &context) = 0;
    virtual void Upgrade() = 0;
    virtual std::unique_ptr<IAbility> Clone() const = 0;
};
