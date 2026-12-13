#include "difficulty_settings.h"
#include <algorithm>
#include <numeric>

DifficultySettings::DifficultySettings(DifficultyLevel level) : level_(level) {}

void DifficultySettings::RollRandomModifiers(std::mt19937 &rng)
{
    active_modifiers_.clear();
    int count = 0;
    if (level_ == DifficultyLevel::kEasy)
    {
        count = 1;
    }
    else if (level_ == DifficultyLevel::kNormal)
    {
        count = 2;
    }
    else
    {
        count = 3;
    }

    std::vector<GameModifier> pool = {
        GameModifier::kSingleAbilityPerTurn,
        GameModifier::kRandomStatusEachTurn,
        GameModifier::kKeepStatusesBetweenLevels,
        GameModifier::kNoAbilityUpgrades};

    std::shuffle(pool.begin(), pool.end(), rng);
    for (int i = 0; i < count; ++i)
    {
        active_modifiers_.push_back(pool[static_cast<size_t>(i)]);
    }
}

void DifficultySettings::SetModifiers(const std::vector<GameModifier> &modifiers)
{
    active_modifiers_.clear();
    for (GameModifier mod : modifiers)
    {
        if (!HasModifier(mod))
        {
            active_modifiers_.push_back(mod);
        }
    }
}

DifficultyLevel DifficultySettings::GetDifficultyLevel() const
{
    return level_;
}

std::string DifficultySettings::GetDifficultyName() const
{
    switch (level_)
    {
    case DifficultyLevel::kEasy:
        return "Easy";
    case DifficultyLevel::kNormal:
        return "Normal";
    case DifficultyLevel::kHard:
        return "Hard";
    }
    return "Normal";
}

double DifficultySettings::GetEnemyStatMultiplier() const
{
    switch (level_)
    {
    case DifficultyLevel::kEasy:
        return 0.8;
    case DifficultyLevel::kNormal:
        return 1.0;
    case DifficultyLevel::kHard:
        return 1.4;
    }
    return 1.0;
}

int DifficultySettings::GetExtraEnemyRank() const
{
    switch (level_)
    {
    case DifficultyLevel::kEasy:
        return 0;
    case DifficultyLevel::kNormal:
        return 1;
    case DifficultyLevel::kHard:
        return 2;
    }
    return 0;
}

bool DifficultySettings::HasModifier(GameModifier modifier) const
{
    return std::find(active_modifiers_.begin(), active_modifiers_.end(), modifier) !=
           active_modifiers_.end();
}

const std::vector<GameModifier> &DifficultySettings::GetActiveModifiers() const
{
    return active_modifiers_;
}

std::string DifficultySettings::GetModifierDescription(GameModifier modifier) const
{
    switch (modifier)
    {
    case GameModifier::kSingleAbilityPerTurn:
        return "Only 1 ability use per turn";
    case GameModifier::kRandomStatusEachTurn:
        return "Random status applied to player each turn";
    case GameModifier::kKeepStatusesBetweenLevels:
        return "Statuses persist between levels";
    case GameModifier::kNoAbilityUpgrades:
        return "Ability upgrades disabled on rank up";
    }
    return "";
}
