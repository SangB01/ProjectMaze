#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>
#include <string>

using namespace Craft;
	class MazeActor : public Actor
	{
		TYPE_DECLARATIONS(MazeActor, Actor)

	public:
		MazeActor(MazeMap* maze, const Vector2& position);
		virtual ~MazeActor();

		virtual void Draw() override;

	private:
		wchar_t TileToChar(TileType type) const;

	private:
		MazeMap* maze = nullptr;

	};



