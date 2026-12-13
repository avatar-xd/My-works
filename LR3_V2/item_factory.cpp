#include "item_factory.h"
#include <random>
#include <stdexcept>
#include "attack_booster_item.h"
#include "energy_cell_item.h"
#include "health_potion_item.h"

std::unique_ptr<IItem> ItemFactory::CreateItem(ItemType type) const
{
    switch (type)
    {
    case ItemType::kHealthPotion:
        return std::make_unique<HealthPotionItem>();
    case ItemType::kEnergyCell:
        return std::make_unique<EnergyCellItem>();
    case ItemType::kAttackBooster:
        return std::make_unique<AttackBoosterItem>();
    default:
        throw std::invalid_argument("Unknown item type!");
    }
}

std::unique_ptr<IItem> ItemFactory::CreateRandomItem() const
{
    static thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 2);
    return CreateItem(static_cast<ItemType>(dist(rng)));
}
