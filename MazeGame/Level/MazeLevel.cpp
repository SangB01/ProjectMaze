#include "MazeLevel.h"
#include <Actor/MazeActor.h>
#include <Util/Util.h>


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

		// 출력 Actor 생성
		SpawnActor<MazeActor>(&leftMaze, leftOrigin);
		SpawnActor<MazeActor>(&rightMaze, rightOrigin);
	}

	void MazeLevel::Tick(float deltaTime) 
	{
	
	}
