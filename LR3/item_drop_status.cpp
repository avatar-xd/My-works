#include "item_drop_status.h"
#include "inventory.h"
#include "item_factory.h"
#include "robot.h"

StatusType ItemDropStatus::GetType() const
{
    return StatusType::kItemDrop;
}

void ItemDropStatus::OnApply(Robot &target)
{
    if (is_processed_)
    {
        return;
    }

    if (!target.IsEnemy() && target.GetInventory() != nullptr)
    {
        ItemFactory factory;
        target.GetMutableInventory()->AddItem(factory.CreateRandomItem());
    }
    is_processed_ = true;
}

void ItemDropStatus::OnTurnEnd(Robot & /*target*/) {}
void ItemDropStatus::ModifyIncomingDamage(int & /*damage*/) {}
int ItemDropStatus::GetAttackBonus() const { return 0; }
bool ItemDropStatus::CanMove() const { return true; }
bool ItemDropStatus::TryConsumeAbilityBlock() { return false; }
void ItemDropStatus::Merge(const IStatus & /*other*/) {}
bool ItemDropStatus::IsExpired() const { return is_processed_; }
int ItemDropStatus::GetRemainingTurns() const { return 0; }
int ItemDropStatus::GetValue() const { return 0; }

std::unique_ptr<IStatus> ItemDropStatus::Clone() const
{
    return std::make_unique<ItemDropStatus>(*this);
}
