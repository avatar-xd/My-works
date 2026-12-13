#pragma once

class RobotFactory
{
public:
    static constexpr int kFactorySize = 2;
    static constexpr int kDefaultSpawnInterval = 5;

    RobotFactory(int top_left_x, int top_left_y, int spawn_interval);

    int GetTopLeftX() const;
    int GetTopLeftY() const;
    int GetBottomRightX() const;
    int GetBottomRightY() const;
    int GetSpawnInterval() const;
    int GetTurnsCounter() const;
    void SetTurnsCounter(int counter);

    bool Contains(int x, int y) const;
    bool Tick();

private:
    int top_left_x_;
    int top_left_y_;
    int bottom_right_x_;
    int bottom_right_y_;
    int spawn_interval_;
    int turns_counter_;
};
