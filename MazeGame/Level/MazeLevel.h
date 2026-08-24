#pragma once

#include <Level/Level.h>
#include <Game/Timer.h>

#include "MazeMap.h"

using namespace Craft;

class EnemyActor;
class EnemySpawner;
class ExitActor;
class Player;

class MazeLevel : public Level
{
	TYPE_DECLARATIONS(MazeLevel, Level)

public:
	MazeLevel();

	virtual ~MazeLevel() = default;

	virtual void OnInitialized() override;

	virtual void Tick(
		float deltaTime
	) override;

private:
	// 실제 미로 데이터
	MazeMap leftMaze;
	MazeMap rightMaze;

	// 미로 화면 위치
	Vector2 leftOrigin =
		Vector2::Zero;

	Vector2 rightOrigin =
		Vector2::Zero;

	// 제한 시간
	Timer timer;

	// 시간 출력
	std::shared_ptr<Actor> timerText;

	// 게임 주요 객체
	std::shared_ptr<Player> player;

	std::shared_ptr<EnemyActor> enemy;

	std::shared_ptr<EnemySpawner>
		enemySpawner;

	std::shared_ptr<ExitActor>
		exitActor;
};