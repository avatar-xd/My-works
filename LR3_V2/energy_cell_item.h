#pragma once
#include "item.h"

class EnergyCellItem : public IItem
{
public:
    static constexpr int kDefaultEnergyAmount = 40;

    explicit EnergyCellItem(int energy_amount = kDefaultEnergyAmount);

    ItemType GetType() const override;
    std::string GetName() const override;
    void Use(Robot &target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int energy_amount_;
};
