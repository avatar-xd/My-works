#include "inventory.h"
#include <stdexcept>
#include <utility>

Inventory::Inventory(size_t max_capacity) : max_capacity_(max_capacity)
{
    if (max_capacity == 0)
    {
        throw std::invalid_argument("Inventory capacity must be greater than zero!");
    }
}

bool Inventory::AddItem(std::unique_ptr<IItem> item)
{
    if (!item || IsFull())
    {
        return false;
    }
    items_.push_back(std::move(item));
    return true;
}

bool Inventory::UseItem(size_t index, Robot &target)
{
    if (index >= items_.size())
    {
        return false;
    }
    items_[index]->Use(target);
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

size_t Inventory::GetSize() const { return items_.size(); }
size_t Inventory::GetMaxCapacity() const { return max_capacity_; }
bool Inventory::IsEmpty() const { return items_.empty(); }
bool Inventory::IsFull() const { return items_.size() >= max_capacity_; }
const std::vector<std::unique_ptr<IItem>> &Inventory::GetItems() const { return items_; }
