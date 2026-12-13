#pragma once
#include <memory>
#include "item.h"
#include "item_type.h"

class ItemFactory
{
public:
    ItemFactory() = default;

    std::unique_ptr<IItem> CreateItem(ItemType type) const;
    std::unique_ptr<IItem> CreateRandomItem() const;
};
