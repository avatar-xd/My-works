#pragma once
#include <cstddef>
#include <memory>
#include <vector>
#include "item.h"

class Robot;

class Inventory
{
public:
    static constexpr size_t kDefaultMaxCapacity = 5;

    explicit Inventory(size_t max_capacity = kDefaultMaxCapacity);

    bool AddItem(std::unique_ptr<IItem> item);
    bool UseItem(size_t index, Robot &target);
    size_t GetSize() const;
    size_t GetMaxCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    const std::vector<std::unique_ptr<IItem>> &GetItems() const;

private:
    size_t max_capacity_;
    std::vector<std::unique_ptr<IItem>> items_;
};
