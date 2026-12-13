#include "cell.h"
#include <stdexcept>

Cell::Cell()
    : is_passable_(true),
      is_explored_(false),
      move_cost_(kNormalMoveCost) {}

Cell::Cell(bool is_passable)
    : is_passable_(is_passable),
      is_explored_(false),
      move_cost_(kNormalMoveCost) {}

bool Cell::IsPassable() const
{
    return is_passable_;
}

int Cell::GetMoveCost() const
{
    return move_cost_;
}

bool Cell::IsExplored() const
{
    return is_explored_;
}

const std::vector<StatusType> &Cell::GetStatuses() const
{
    return statuses_;
}

bool Cell::HasStatuses() const
{
    return !statuses_.empty();
}

void Cell::SetPassable(bool passable)
{
    is_passable_ = passable;
}

void Cell::SetMoveCost(int cost)
{
    if (cost <= 0)
    {
        throw std::invalid_argument("Move cost must be greater than zero!");
    }
    move_cost_ = cost;
}

void Cell::SetExplored(bool explored)
{
    is_explored_ = explored;
}

void Cell::AddStatus(StatusType type)
{
    if (static_cast<int>(statuses_.size()) >= kMaxStatuses)
    {
        throw std::logic_error("Cell cannot hold more than kMaxStatuses statuses!");
    }
    statuses_.push_back(type);
}

void Cell::RemoveRandomStatus(std::mt19937 &rng)
{
    if (statuses_.empty())
    {
        return;
    }
    std::uniform_int_distribution<size_t> dist(0, statuses_.size() - 1);
    size_t index = dist(rng);
    statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(index));
}