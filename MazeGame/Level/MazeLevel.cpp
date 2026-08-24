#include "MazeLevel.h"

#include <Actor/EnemyActor.h>
#include <Actor/EnemySpawner.h>
#include <Actor/ExitActor.h>
#include <Actor/KeyActor.h>
#include <Actor/MazeActor.h>
#include <Actor/Player.h>
#include <Actor/PortalActor.h>

#include <Engine/Engine.h>

#include <Game/Game.h>

#include <Input/Input.h>

#include <Level/ClearLevel.h>
#include <Level/FailedLevel.h>

#include <Util/Util.h>

#include <Windows.h>
#include <cmath>

MazeLevel::MazeLevel()
	: leftMaze(27, 19),
	rightMaze(27, 19),
	timer(40.0f)
{
}

void MazeLevel::OnInitialized()
{
	super::OnInitialized();

	Util::SetRandomSeed();

	// ----------------------------
	// 미로 생성
	// ----------------------------

	leftMaze.Generate();
	rightMaze.Generate();

	leftOrigin =
		Vector2(12, 5);

	const int mazeGap = 8;

	rightOrigin =
		Vector2(
			leftOrigin.x +
			leftMaze.GetWidth() +
			mazeGap,

			leftOrigin.y
		);

	// Enemy 생성 범위 계산
	Vector2 mazeLeftTop =
		leftOrigin;

	Vector2 mazeRightBottom(
		rightOrigin.x +
		rightMaze.GetWidth() - 1,

		rightOrigin.y +
		rightMaze.GetHeight() - 1
	);

	// ----------------------------
	// 미로 출력
	// ----------------------------

	SpawnActor<MazeActor>(
		&leftMaze,
		leftOrigin
	);

	SpawnActor<MazeActor>(
		&rightMaze,
		rightOrigin
	);

	// ----------------------------
	// Player
	// ----------------------------

	Vector2 playerStartPosition(
		1,
		1
	);

	player =
		SpawnActor<Player>(
			&leftMaze,
			leftOrigin,
			playerStartPosition
		);

	// ----------------------------
	// Portal
	// ----------------------------

	SpawnActor<PortalActor>(
		player,
		&leftMaze,
		leftOrigin,
		&rightMaze,
		rightOrigin
	);

	// ----------------------------
	// Exit
	// ----------------------------

	exitActor =
		SpawnActor<ExitActor>(
			&rightMaze,
			rightOrigin
		);

	// ----------------------------
	// Key
	// ----------------------------

	SpawnActor<KeyActor>(
		&leftMaze,
		leftOrigin
	);

	// ----------------------------
	// Enemy Spawner
	// ----------------------------

	enemySpawner =
		SpawnActor<EnemySpawner>(
			mazeLeftTop,
			mazeRightBottom,
			player
		);

	// ----------------------------
	// Timer UI
	// ----------------------------

	timerText =
		SpawnActor<Actor>(
			L"Time : ",
			Vector2(38, 2),
			Color::White
		);
}

void MazeLevel::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	// ----------------------------
	// Clear 판정
	// ----------------------------

	if (
		exitActor &&
		exitActor->IsClearRequested())
	{
		Engine::Get()
			.AddNewLevel<ClearLevel>();

		return;
	}

	// ----------------------------
	// Failed 판정
	// ----------------------------

	if (
		enemy &&
		enemy->HasHitPlayer())
	{
		Engine::Get()
			.AddNewLevel<FailedLevel>();

		return;
	}

	// ----------------------------
	// Timer
	// ----------------------------

	timer.Tick(deltaTime);

	int remainingTime =
		static_cast<int>(
			std::ceil(
				timer.RemainTime()
			)
			);

	if (timerText)
	{
		timerText->ChangeImage(
			L"Time : " +
			std::to_wstring(
				remainingTime
			)
		);
	}

	// ----------------------------
	// 제한시간 종료 → Enemy 생성
	// ----------------------------

	if (
		timer.IsTimeOut() &&
		!enemy &&
		enemySpawner)
	{
		enemy =
			enemySpawner
			->SpawnEnemy();
	}

	// ----------------------------
	// Pause
	// ----------------------------

	if (
		Input::Get()
		.GetKeyDown(VK_ESCAPE))
	{
		Game& game =
			dynamic_cast<Game&>(
				Engine::Get()
				);

		game.ToggleMenu();
	}
}