#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;

class ExitActor : public Actor
{
	TYPE_DECLARATIONS(ExitActor, Actor)

public:
	ExitActor(
		MazeMap* maze,
		const Vector2& mazeOrigin
	);

	virtual void OnCollision(
		const std::shared_ptr<Actor>& other
	) override;

	inline bool IsClearRequested() const
	{
		return clearRequested;
	}

private:
	bool clearRequested = false;
};