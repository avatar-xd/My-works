#include "health_potion_item.h"
#include <stdexcept>
#include "robot.h"

HealthPotionItem::HealthPotionItem(int heal_amount) : heal_amount_(heal_amount)
{
    if (heal_amount <= 0)
    {
        throw std::invalid_argument("Heal amount must be positive!");
    }
}

ItemType HealthPotionItem::GetType() const
{
    return ItemType::kHealthPotion;
}

std::string HealthPotionItem::GetName() const
{
    return "Repair Kit (+" + std::to_string(heal_amount_) + " HP)";
}

void HealthPotionItem::Use(Robot &target)
{
    target.AddHp(heal_amount_);
}

std::unique_ptr<IItem> HealthPotionItem::Clone() const
{
    return std::make_unique<HealthPotionItem>(*this);
}
