#include "robot.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Robot::Robot(bool is_enemy)
    : is_enemy_(is_enemy),
      current_xp_(0),
      new_lvl_xp_(kDefaultNewLevelXp),
      level_(1),
      vision_range_(kDefaultVisionRange)
{
    if (is_enemy_)
    {
        max_hp_ = kDefaultMaxHp;
        max_energy_ = kDefaultMaxEnergy;
        attack_dmg_ = kDefaultAttackDmg;
        speed_ = kDefaultSpeed;
    }
    else
    {
        max_hp_ = kPlayerMaxHp;
        max_energy_ = kPlayerMaxEnergy;
        attack_dmg_ = kPlayerAttackDmg;
        speed_ = kPlayerSpeed;
        inventory_ = std::make_unique<Inventory>();
    }
    current_hp_ = max_hp_;
    current_energy_ = max_energy_;
}

int Robot::GetCurrentHp() const { return current_hp_; }
int Robot::GetMaxHp() const { return max_hp_; }
int Robot::GetCurrentEnergy() const { return current_energy_; }
int Robot::GetMaxEnergy() const { return max_energy_; }
int Robot::GetCurrentXp() const { return current_xp_; }
int Robot::GetNewLevelXp() const { return new_lvl_xp_; }
int Robot::GetLevel() const { return level_; }
int Robot::GetBaseAttackDmg() const { return attack_dmg_; }
int Robot::GetAttackDmg() const
{
    int total_dmg = attack_dmg_;
    for (const auto &status : statuses_)
    {
        total_dmg += status->GetAttackBonus();
    }
    return total_dmg;
}
int Robot::GetSpeed() const { return speed_; }
int Robot::GetVisionRange() const { return vision_range_; }
int Robot::GetPendingRankChoices() const { return pending_rank_choices_; }
bool Robot::IsEnemy() const { return is_enemy_; }
bool Robot::IsDead() const { return current_hp_ <= 0; }

void Robot::SetSpeed(int speed)
{
    if (speed <= 0)
    {
        throw std::invalid_argument("Speed must be positive!");
    }
    speed_ = speed;
}

void Robot::SetVisionRange(int range)
{
    if (range < 0)
    {
        throw std::invalid_argument("Vision range cannot be negative!");
    }
    vision_range_ = range;
}

void Robot::AddHp(int value)
{
    if (value <= 0 || IsDead())
        return;
    current_hp_ = std::min(max_hp_, current_hp_ + value);
}

void Robot::TakeDamage(int value)
{
    if (value <= 0 || IsDead())
    {
        return;
    }

    int remaining_damage = value;
    for (auto &status : statuses_)
    {
        status->ModifyIncomingDamage(remaining_damage);
    }
    CleanupExpiredStatuses();

    if (remaining_damage > 0)
    {
        current_hp_ = std::max(0, current_hp_ - remaining_damage);
    }
}

void Robot::TakeDirectDamage(int value)
{
    if (value <= 0 || IsDead())
    {
        return;
    }
    current_hp_ = std::max(0, current_hp_ - value);
}

void Robot::AddEnergy(int value)
{
    if (value <= 0 || IsDead())
        return;
    current_energy_ = std::min(max_energy_, current_energy_ + value);
}

bool Robot::SpendEnergy(int value)
{
    if (value < 0 || current_energy_ < value || IsDead())
    {
        return false;
    }
    current_energy_ -= value;
    return true;
}

void Robot::RestoreEnergyTurn()
{
    AddEnergy(kTurnEnergyRestore);
}

void Robot::AddXp(int value)
{
    if (value <= 0 || is_enemy_ || IsDead())
        return;
    current_xp_ += value;
    CheckLevelUp();
}

void Robot::CheckLevelUp()
{
    while (current_xp_ >= new_lvl_xp_)
    {
        current_xp_ -= new_lvl_xp_;
        level_++;
        max_hp_ += kLevelUpHpBonus;
        max_energy_ += kLevelUpEnergyBonus;
        current_hp_ = max_hp_;
        current_energy_ = max_energy_;
        new_lvl_xp_ += kLevelUpXpRequirementBonus;
        attack_dmg_ += kLevelUpDmgBonus;
        ++pending_rank_choices_;
    }
}

void Robot::Interact(Robot &target)
{
    if (IsDead() || target.IsDead())
        return;

    if (is_enemy_ != target.IsEnemy())
    {
        target.TakeDamage(GetAttackDmg());
    }
    else
    {
        target.AddHp(kAllyHealValue);
    }
}

void Robot::ApplyStatus(std::unique_ptr<IStatus> status)
{
    if (!status || IsDead())
    {
        return;
    }

    status->OnApply(*this);
    if (status->IsExpired())
    {
        return;
    }

    for (auto &existing : statuses_)
    {
        if (existing->GetType() == status->GetType())
        {
            existing->Merge(*status);
            return;
        }
    }
    statuses_.push_back(std::move(status));
}

void Robot::ProcessTurnEndStatuses()
{
    if (IsDead())
    {
        return;
    }

    for (auto &status : statuses_)
    {
        status->OnTurnEnd(*this);
    }
    CleanupExpiredStatuses();
}

bool Robot::CanMove() const
{
    for (const auto &status : statuses_)
    {
        if (!status->CanMove())
        {
            return false;
        }
    }
    return true;
}

bool Robot::TryUseAbility()
{
    for (auto &status : statuses_)
    {
        if (status->TryConsumeAbilityBlock())
        {
            CleanupExpiredStatuses();
            return false;
        }
    }
    return true;
}

bool Robot::HasStatus(StatusType type) const
{
    for (const auto &status : statuses_)
    {
        if (status->GetType() == type)
        {
            return true;
        }
    }
    return false;
}

const std::vector<std::unique_ptr<IStatus>> &Robot::GetStatuses() const
{
    return statuses_;
}

void Robot::AddAbility(std::unique_ptr<IAbility> ability)
{
    if (!ability || HasAbility(ability->GetType()))
    {
        return;
    }
    abilities_.push_back(std::move(ability));
}

bool Robot::HasAbility(AbilityType type) const
{
    for (const auto &ability : abilities_)
    {
        if (ability->GetType() == type)
        {
            return true;
        }
    }
    return false;
}

bool Robot::UpgradeAbility(size_t index)
{
    if (index >= abilities_.size())
    {
        return false;
    }
    abilities_[index]->Upgrade();
    return true;
}

const std::vector<std::unique_ptr<IAbility>> &Robot::GetAbilities() const
{
    return abilities_;
}

bool Robot::HasPendingRankChoice() const
{
    return pending_rank_choices_ > 0;
}

void Robot::ConsumeRankChoice()
{
    if (pending_rank_choices_ > 0)
    {
        --pending_rank_choices_;
    }
}

const Inventory *Robot::GetInventory() const
{
    return inventory_.get();
}

Inventory *Robot::GetMutableInventory()
{
    return inventory_.get();
}

bool Robot::UseInventoryItem(size_t index)
{
    if (!inventory_)
    {
        return false;
    }
    return inventory_->UseItem(index, *this);
}

void Robot::ApplyEnemyScaling(int target_rank, double stat_multiplier)
{
    if (!is_enemy_)
    {
        return;
    }
    if (target_rank < 1)
    {
        target_rank = 1;
    }
    if (stat_multiplier <= 0.0)
    {
        throw std::invalid_argument("Stat multiplier must be positive!");
    }

    int rank_delta = target_rank - level_;
    if (rank_delta > 0)
    {
        level_ = target_rank;
        max_hp_ += rank_delta * kLevelUpHpBonus;
        max_energy_ += rank_delta * kLevelUpEnergyBonus;
        attack_dmg_ += rank_delta * kLevelUpDmgBonus;
    }

    max_hp_ = std::max(1, static_cast<int>(std::round(max_hp_ * stat_multiplier)));
    attack_dmg_ = std::max(1, static_cast<int>(std::round(attack_dmg_ * stat_multiplier)));
    current_hp_ = max_hp_;
    current_energy_ = max_energy_;
}

void Robot::PrepareForNextLevel(bool keep_statuses)
{
    current_energy_ = max_energy_;
    if (!keep_statuses)
    {
        statuses_.clear();
    }
}

void Robot::RestoreState(int level,
                         int current_hp,
                         int max_hp,
                         int current_energy,
                         int max_energy,
                         int current_xp,
                         int new_lvl_xp,
                         int base_attack_dmg,
                         int speed,
                         int vision_range,
                         int pending_rank_choices)
{
    if (level < 1 || max_hp <= 0 || current_hp < 0 || current_hp > max_hp ||
        max_energy <= 0 || current_energy < 0 || current_energy > max_energy ||
        current_xp < 0 || new_lvl_xp <= 0 || base_attack_dmg <= 0 ||
        speed <= 0 || vision_range < 0 || pending_rank_choices < 0)
    {
        throw std::invalid_argument("Corrupted robot attributes in save file!");
    }

    level_ = level;
    current_hp_ = current_hp;
    max_hp_ = max_hp;
    current_energy_ = current_energy;
    max_energy_ = max_energy;
    current_xp_ = current_xp;
    new_lvl_xp_ = new_lvl_xp;
    attack_dmg_ = base_attack_dmg;
    speed_ = speed;
    vision_range_ = vision_range;
    pending_rank_choices_ = pending_rank_choices;
    statuses_.clear();
    abilities_.clear();
    if (!is_enemy_)
    {
        inventory_ = std::make_unique<Inventory>();
    }
}

void Robot::CleanupExpiredStatuses()
{
    statuses_.erase(
        std::remove_if(statuses_.begin(),
                       statuses_.end(),
                       [](const std::unique_ptr<IStatus> &status)
                       {
                           return status->IsExpired();
                       }),
        statuses_.end());
}
