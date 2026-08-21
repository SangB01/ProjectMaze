#include "MazeLevel.h"
#include <Actor/MazeActor.h>
#include <Actor/ExitActor.h>
#include <Actor/KeyActor.h>
#include <Actor/EnemySpawner.h>
#include <Actor/PortalActor.h>
#include <Util/Util.h>
#include <Input/Input.h>
#include <Game/Game.h>
#include <Windows.h>
#include <cmath>
#include <Actor/Player.h>


MazeLevel::MazeLevel()
	: leftMaze(27, 19), rightMaze(27, 19), timer(40.0f)
{
}
MazeLevel::~MazeLevel()
{
}
void MazeLevel::OnInitialized()
{
	super::OnInitialized();

	Util::SetRandomSeed();

	// 미로 생성
	leftMaze.Generate();
	rightMaze.Generate();

	// 미로가 화면에서 시작할 위치
	leftOrigin = Vector2(12, 5);

	// 미로 사이 간격
	const int mazeGap = 8;

	// 오른쪽 미로 생성 시작 위치
	rightOrigin = Vector2(
		leftOrigin.x + leftMaze.GetWidth() + mazeGap,
		leftOrigin.y);

	Vector2 mazeLeftTop =
		leftOrigin;

	Vector2 mazeRightBottom(
		rightOrigin.x + rightMaze.GetWidth() - 1,
		rightOrigin.y + rightMaze.GetHeight() - 1);

	SpawnActor<PortalActor>(&leftMaze, leftOrigin, &rightMaze, rightOrigin);

	enemySpawner = SpawnActor<EnemySpawner>(mazeLeftTop,mazeRightBottom);

	// 출력 MazeActor 생성
	SpawnActor<MazeActor>(&leftMaze, leftOrigin);
	SpawnActor<MazeActor>(&rightMaze, rightOrigin);

	// 플레이어 시작 위치 (임시)
	Vector2 playerStartPosition(1, 1);

	// 플레이어 생성
	player = SpawnActor<Player>(&leftMaze, leftOrigin, playerStartPosition);

	SpawnActor<ExitActor>(&rightMaze, rightOrigin);

	SpawnActor<KeyActor>(&leftMaze, leftOrigin);


	timerText = SpawnActor<Actor>(L"Time : ", Vector2(38, 2), Color::White);


}

void MazeLevel::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	timer.Tick(deltaTime);

	int Timer = static_cast<int>(std::ceill(timer.RemainTime()));
	if (timerText) {
		timerText->ChangeImage(
			L"Time : " + std::to_wstring(Timer));
	}

	if (timer.IsTimeOut() && !enemy && enemySpawner){
		enemy = enemySpawner->SpawnEnemy();
		}

		if (Input::Get().GetKeyDown(VK_ESCAPE)) {
			Game& gmae = dynamic_cast<Game&>(Engine::Get());
			gmae.ToggleMenu();
		}
	}

