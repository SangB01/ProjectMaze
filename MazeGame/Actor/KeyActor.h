#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;

class KeyActor : public Actor
{
	TYPE_DECLARATIONS(KeyActor, Actor)

public:
	KeyActor(
		MazeMap* maze,
		const Vector2& mazeOrigin
	);

	virtual void OnCollision(
		const std::shared_ptr<Actor>& other
	) override;
};