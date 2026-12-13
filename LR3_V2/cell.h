#pragma once
#include <random>
#include <vector>
#include "status_type.h"

class Cell
{
public:
    static constexpr int kNormalMoveCost = 1;
    static constexpr int kMaxStatuses = 2;

    Cell();
    explicit Cell(bool is_passable);

    bool IsPassable() const;
    int GetMoveCost() const;
    bool IsExplored() const;
    const std::vector<StatusType> &GetStatuses() const;
    bool HasStatuses() const;

    void SetPassable(bool passable);
    void SetMoveCost(int cost);
    void SetExplored(bool explored);
    void AddStatus(StatusType type);
    void RemoveRandomStatus(std::mt19937 &rng);

private:
    bool is_passable_;
    bool is_explored_;
    int move_cost_;
    std::vector<StatusType> statuses_;
};
