#pragma once
#include <vector>

class MapData;
struct RobotActor;

struct AbilityContext
{
    RobotActor &caster;
    MapData &map;
    RobotActor &player;
    std::vector<RobotActor> &enemies;
    int target_x = 0;
    int target_y = 0;
};
