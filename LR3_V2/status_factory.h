#pragma once
#include <memory>
#include "status.h"
#include "status_type.h"

class StatusFactory
{
public:
    static constexpr int kDefaultSlowTurns = 1;
    static constexpr int kDefaultBurnTurns = 3;
    static constexpr int kDefaultBurnDamage = 10;
    static constexpr int kDefaultShieldCapacity = 30;

    StatusFactory() = default;

    std::unique_ptr<IStatus> CreateStatus(StatusType type) const;
    std::unique_ptr<IStatus> CreateStatusFromState(StatusType type,
                                                   int remaining_turns,
                                                   int value) const;
};
