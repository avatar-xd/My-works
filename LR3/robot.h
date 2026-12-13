#pragma once
#include <memory>
#include <vector>
#include "ability.h"
#include "ability_type.h"
#include "inventory.h"
#include "status.h"
#include "status_type.h"

class Robot
{
public:
    static constexpr int kDefaultMaxHp = 100;
    static constexpr int kDefaultMaxEnergy = 100;
    static constexpr int kDefaultNewLevelXp = 100;
    static constexpr int kDefaultAttackDmg = 25;
    static constexpr int kDefaultSpeed = 2;
    static constexpr int kDefaultVisionRange = 4;

    static constexpr int kPlayerMaxHp = 100;
    static constexpr int kPlayerMaxEnergy = 100;
    static constexpr int kPlayerAttackDmg = 50;
    static constexpr int kPlayerSpeed = 3;

    static constexpr int kLevelUpHpBonus = 25;
    static constexpr int kLevelUpEnergyBonus = 25;
    static constexpr int kLevelUpDmgBonus = 10;
    static constexpr int kLevelUpXpRequirementBonus = 25;

    static constexpr int kAllyHealValue = 25;
    static constexpr int kTurnEnergyRestore = 20;

    explicit Robot(bool is_enemy);
    Robot(Robot &&other) noexcept = default;
    Robot &operator=(Robot &&other) noexcept = default;
    Robot(const Robot &) = delete;
    Robot &operator=(const Robot &) = delete;

    int GetCurrentHp() const;
    int GetMaxHp() const;
    int GetCurrentEnergy() const;
    int GetMaxEnergy() const;
    int GetCurrentXp() const;
    int GetNewLevelXp() const;
    int GetLevel() const;
    int GetBaseAttackDmg() const;
    int GetAttackDmg() const;
    int GetSpeed() const;
    int GetVisionRange() const;
    int GetPendingRankChoices() const;
    bool IsEnemy() const;
    bool IsDead() const;

    void SetSpeed(int speed);
    void SetVisionRange(int range);

    void AddHp(int value);
    void TakeDamage(int value);
    void TakeDirectDamage(int value);
    void AddEnergy(int value);
    bool SpendEnergy(int value);
    void RestoreEnergyTurn();
    void AddXp(int value);

    void Interact(Robot &target);

    void ApplyStatus(std::unique_ptr<IStatus> status);
    void ProcessTurnEndStatuses();
    bool CanMove() const;
    bool TryUseAbility();
    bool HasStatus(StatusType type) const;
    const std::vector<std::unique_ptr<IStatus>> &GetStatuses() const;

    void AddAbility(std::unique_ptr<IAbility> ability);
    bool HasAbility(AbilityType type) const;
    bool UpgradeAbility(size_t index);
    const std::vector<std::unique_ptr<IAbility>> &GetAbilities() const;

    bool HasPendingRankChoice() const;
    void ConsumeRankChoice();

    const Inventory *GetInventory() const;
    Inventory *GetMutableInventory();
    bool UseInventoryItem(size_t index);

    void ApplyEnemyScaling(int target_rank, double stat_multiplier);
    void PrepareForNextLevel(bool keep_statuses);
    void RestoreState(int level,
                      int current_hp,
                      int max_hp,
                      int current_energy,
                      int max_energy,
                      int current_xp,
                      int new_lvl_xp,
                      int base_attack_dmg,
                      int speed,
                      int vision_range,
                      int pending_rank_choices);

private:
    bool is_enemy_;
    int current_hp_;
    int max_hp_;
    int current_energy_;
    int max_energy_;
    int current_xp_;
    int new_lvl_xp_;
    int attack_dmg_;
    int level_;
    int speed_;
    int vision_range_;
    int pending_rank_choices_ = 0;
    std::vector<std::unique_ptr<IStatus>> statuses_;
    std::vector<std::unique_ptr<IAbility>> abilities_;
    std::unique_ptr<Inventory> inventory_;

    void CheckLevelUp();
    void CleanupExpiredStatuses();
};
