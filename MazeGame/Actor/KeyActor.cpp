#include "KeyActor.h"

KeyActor::KeyActor(MazeMap* maze, const Vector2& mazeOrigin)
	:super(L"K", mazeOrigin + mazePosition, Color::Red)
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
