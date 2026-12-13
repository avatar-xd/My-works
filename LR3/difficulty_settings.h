#pragma once
#include <random>
#include <string>
#include <vector>

enum class DifficultyLevel
{
    kEasy,
    kNormal,
    kHard
};

enum class GameModifier
{
    kSingleAbilityPerTurn,
    kRandomStatusEachTurn,
    kKeepStatusesBetweenLevels,
    kNoAbilityUpgrades
};

class DifficultySettings
{
public:
    explicit DifficultySettings(DifficultyLevel level = DifficultyLevel::kNormal);

    void RollRandomModifiers(std::mt19937 &rng);
    void SetModifiers(const std::vector<GameModifier> &modifiers);

    DifficultyLevel GetDifficultyLevel() const;
    std::string GetDifficultyName() const;
    double GetEnemyStatMultiplier() const;
    int GetExtraEnemyRank() const;
    bool HasModifier(GameModifier modifier) const;
    const std::vector<GameModifier> &GetActiveModifiers() const;
    std::string GetModifierDescription(GameModifier modifier) const;

private:
    DifficultyLevel level_;
    std::vector<GameModifier> active_modifiers_;
};
