#include "ExitActor.h"

#include <Actor/Player.h>
#include <Level/MazeLevel.h>

ExitActor::ExitActor(MazeMap* maze, const Vector2& mazeOrigin)
	:super(L"T", Vector2::Zero, Color::Green), maze(maze), mazeOrigin(mazeOrigin)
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

void ExitActor::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	std::shared_ptr<MazeLevel> mazeLevel = Cast<MazeLevel>(GetOwner());

	if (!mazeLevel) {
		return;
	}

	std::shared_ptr<Player> player = mazeLevel->GetPlayer();
	if (!player) {
		return;
	}

	if (player->GetMaze() != maze) {
		return;
	}

	if (!player->HasKey()) {
		return;
	}
}
