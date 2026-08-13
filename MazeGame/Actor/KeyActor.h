#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;
// Key 액터 관리 클래스
class KeyActor : public Actor
{
	TYPE_DECLARATIONS(KeyActor, Actor)

public:
	KeyActor(MazeMap* maze, const Vector2& mazeOrigin);

private:
	MazeMap* maze = nullptr;

	Vector2 mazePosition;
	Vector2 mazeOrigin;

};

