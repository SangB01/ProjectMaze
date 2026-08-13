#include "ExitActor.h"

ExitActor::ExitActor(MazeMap* maze, const Vector2& mazeOrigin)
	:super(L"T", mazeOrigin + mazePosition, Color::Green)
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
