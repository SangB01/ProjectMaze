#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

// 포탈 시스템 - 양쪽 미로에서 반대 방향으로 이동을 시켜주는 시스템
// 포탈의 전반적인 시스템 컨트롤
using namespace Craft;
class PortalActor : public Actor
{
	TYPE_DECLARATIONS(PortalActor, Actor)
public:
	PortalActor(MazeMap* leftMaze, const Vector2& leftOrigin,
		MazeMap* rightMaze, const Vector2& rightOrigin);

	bool PortalDestination(MazeMap* currentMaze, TileType portalType,
		MazeMap*& outMaze, Vector2& outOrigin, Vector2& outPosition);
	
private:
	MazeMap* leftMaze = nullptr;
	MazeMap* rightMaze = nullptr;

	Vector2 leftOrigin = Vector2::Zero;
	Vector2 rightOrigin = Vector2::Zero;

};

