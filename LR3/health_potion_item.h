#pragma once
#include "item.h"

class HealthPotionItem : public IItem
{
public:
    static constexpr int kDefaultHealAmount = 40;

    explicit HealthPotionItem(int heal_amount = kDefaultHealAmount);

    ItemType GetType() const override;
    std::string GetName() const override;
    void Use(Robot &target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int heal_amount_;
};
