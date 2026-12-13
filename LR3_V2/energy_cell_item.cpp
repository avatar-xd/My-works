#include "energy_cell_item.h"
#include <stdexcept>
#include "robot.h"

EnergyCellItem::EnergyCellItem(int energy_amount) : energy_amount_(energy_amount)
{
    if (energy_amount <= 0)
    {
        throw std::invalid_argument("Energy amount must be positive!");
    }
}

ItemType EnergyCellItem::GetType() const
{
    return ItemType::kEnergyCell;
}

std::string EnergyCellItem::GetName() const
{
    return "Energy Cell (+" + std::to_string(energy_amount_) + " EN)";
}

void EnergyCellItem::Use(Robot &target)
{
    target.AddEnergy(energy_amount_);
}

std::unique_ptr<IItem> EnergyCellItem::Clone() const
{
    return std::make_unique<EnergyCellItem>(*this);
}
