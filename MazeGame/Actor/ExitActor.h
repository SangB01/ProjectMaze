#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;
class ExitActor : public Actor
{
	TYPE_DECLARATIONS(ExitActor, Actor)

public:
	ExitActor(
		MazeMap* maze, const Vector2& mazeOrigin);

	virtual void Tick(float deltaTime) override;

private:
	MazeMap* maze = nullptr;

	Vector2 mazePosition;
	Vector2 mazeOrigin;

};

