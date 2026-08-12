#include "MazeLevel.h"
#include <Actor/MazeActor.h>
#include <Util/Util.h>
#include <Input/Input.h>
#include <Game/Game.h>
#include <Windows.h>
#include <Actor/Player.h>


	MazeLevel::MazeLevel()
		: leftMaze(27,19),rightMaze(27,19)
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
		Vector2 leftOrigin(12, 5);

		// 미로 사이 간격
		const int mazeGap = 8;

		// 오른쪽 미로 생성 시작 위치
		Vector2 rightOrigin(
			leftOrigin.x + leftMaze.GetWidth() + mazeGap,
			leftOrigin.y);

		// 출력 MazeActor 생성
		SpawnActor<MazeActor>(&leftMaze, leftOrigin);
		SpawnActor<MazeActor>(&rightMaze, rightOrigin);

		// 플레이어 시작 위치 (임시)
		Vector2 playerStartPosition(1, 1);

		// 플레이어 생성
		SpawnActor<Player>(&leftMaze, leftOrigin, playerStartPosition);
	}

	void MazeLevel::Tick(float deltaTime) 
	{
		super::Tick(deltaTime);
		if (Input::Get().GetKeyDown(VK_ESCAPE)) {
			Game& gmae = dynamic_cast<Game&>(Engine::Get());
			gmae.ToggleMenu();
		}
	}
