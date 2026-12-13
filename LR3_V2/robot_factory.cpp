#include "robot_factory.h"
#include <stdexcept>

RobotFactory::RobotFactory(int top_left_x, int top_left_y, int spawn_interval)
{
    if (top_left_x < 0 || top_left_y < 0)
    {
        throw std::invalid_argument("Factory coordinates cannot be negative!");
    }
    if (spawn_interval <= 0)
    {
        throw std::invalid_argument("Spawn interval must be greater than zero!");
    }

    top_left_x_ = top_left_x;
    top_left_y_ = top_left_y;

    bottom_right_x_ = top_left_x + kFactorySize - 1;
    bottom_right_y_ = top_left_y + kFactorySize - 1;

    spawn_interval_ = spawn_interval;
    turns_counter_ = 0;
}

int RobotFactory::GetTopLeftX() const { return top_left_x_; }
int RobotFactory::GetTopLeftY() const { return top_left_y_; }
int RobotFactory::GetBottomRightX() const { return bottom_right_x_; }
int RobotFactory::GetBottomRightY() const { return bottom_right_y_; }
int RobotFactory::GetSpawnInterval() const { return spawn_interval_; }
int RobotFactory::GetTurnsCounter() const { return turns_counter_; }

void RobotFactory::SetTurnsCounter(int counter)
{
    if (counter < 0 || counter >= spawn_interval_)
    {
        throw std::invalid_argument("Invalid factory turns counter!");
    }
    turns_counter_ = counter;
}

bool RobotFactory::Contains(int x, int y) const
{
    return x >= top_left_x_ && x <= bottom_right_x_ &&
           y >= top_left_y_ && y <= bottom_right_y_;
}

bool RobotFactory::Tick()
{
    turns_counter_++;
    if (turns_counter_ >= spawn_interval_)
    {
        turns_counter_ = 0;
        return true;
    }
    return false;
}
