#include "KeyActor.h"
#include <Actor/Player.h>
#include <Level/MazeLevel.h>

KeyActor::KeyActor(MazeMap* maze, const Vector2& mazeOrigin)
	:super(L"K", Vector2::Zero, Color::Red), maze(maze), mazeOrigin(mazeOrigin)
{
	sortingOrder = 5;

	if (!maze) {
		return;
	}

	if (!maze->randomPathPosition(mazePosition)) {
		return;
	}

	SetPosition(mazeOrigin + mazePosition);
}

void KeyActor::Tick(float deltaTime) {
	super::Tick(deltaTime);
	
	std::shared_ptr<MazeLevel> mazeLevel = Cast<MazeLevel>(GetOwner());

	if (!mazeLevel) {
		return;
	}

	std::shared_ptr<Player> player = mazeLevel->GetPlayer();

	// 다른 미로면 획득 불가능
	if (player->GetMaze() != maze) {
		return;
	}

	if (player->GetMazePosition() != mazePosition) {
		return;
	}
	player->SetHasKey(true);
	Destroy();
}
