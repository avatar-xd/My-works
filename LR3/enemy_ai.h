#pragma once
#include "game_engine.h"
#include "robot_actor.h"

class EnemyAi
{
public:
	EnemyAi() = default;

	void ProcessTurn(GameEngine &engine) const;

private:
	static constexpr double kHealHpThresholdRatio = 0.6;

	void ProcessSingleEnemy(GameEngine &engine, RobotActor &enemy) const;
	void TryUseEnemyAbilities(GameEngine &engine, RobotActor &enemy) const;
	bool TryUseTeleportTowardPlayer(GameEngine &engine,
									RobotActor &enemy,
									size_t ability_index) const;
};
