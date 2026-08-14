#include "MazeLevel.h"
#include <Actor/MazeActor.h>
#include <Actor/ExitActor.h>
#include <Actor/KeyActor.h>
#include <Actor/EnemySpawner.h>
#include <Util/Util.h>
#include <Input/Input.h>
#include <Game/Game.h>
#include <Windows.h>
#include <cmath>
#include <Actor/Player.h>


MazeLevel::MazeLevel()
	: leftMaze(27, 19), rightMaze(27, 19), timer(60.0f)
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

	TileType portalType[] = {
		TileType::Portal1,
		TileType::Portal2,
		TileType::Portal3,
	};

	// 포탈 생성
	for (TileType portalType : portalType) {
		Vector2 leftportalPosition;
		Vector2 rightportalPosition;

		if (leftMaze.randomPathPosition(leftportalPosition)) {
			leftMaze.SetTile(
				leftportalPosition,
				portalType
			);
		}
		if (rightMaze.randomPathPosition(rightportalPosition)) {
			rightMaze.SetTile(
				rightportalPosition,
				portalType
			);
		}
	}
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

	enemySpawner = SpawnActor<EnemySpawner>(mazeLeftTop,mazeRightBottom);

	// 출력 MazeActor 생성
	SpawnActor<MazeActor>(&leftMaze, leftOrigin);
	SpawnActor<MazeActor>(&rightMaze, rightOrigin);

	// 플레이어 시작 위치 (임시)
	Vector2 playerStartPosition(1, 1);

	// 플레이어 생성
	player = SpawnActor<Player>(&leftMaze, leftOrigin, playerStartPosition);

	SpawnActor<ExitActor>(&rightMaze, rightOrigin);

	keyActor = SpawnActor<KeyActor>(&leftMaze, leftOrigin); // 키 값을 저장을 하면서 생성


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

	bool MazeLevel::PortalDestination(MazeMap* currentMaze, TileType portalType, MazeMap*& outMaze, Vector2& outOrigin, Vector2& outPosition)
	{
		// 타일 유형 확인
		if (portalType != TileType::Portal1 &&
			portalType != TileType::Portal2 &&
			portalType != TileType::Portal3) 
		{
			return false;
		}

		// 위치 이동
		if (currentMaze == &leftMaze) {
			if (!rightMaze.TilePosition(portalType, outPosition)) {
				return false;
			}
			outMaze = &rightMaze;
			outOrigin = rightOrigin;

			return true;
		}
		if (currentMaze == &rightMaze) {
			if (!leftMaze.TilePosition(portalType, outPosition)) {
				return false;
			}
			outMaze = &leftMaze;
			outOrigin = leftOrigin;

			return true;
		}
		return false;
	}
