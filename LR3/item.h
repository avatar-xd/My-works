#pragma once
#include <memory>
#include <string>
#include "item_type.h"

class Robot;

class IItem
{
public:
    virtual ~IItem() = default;

    virtual ItemType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual void Use(Robot &target) = 0;
    virtual std::unique_ptr<IItem> Clone() const = 0;
};
