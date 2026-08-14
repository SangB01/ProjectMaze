#include "PortalActor.h"

PortalActor::PortalActor(MazeMap* leftMaze, const Vector2& leftOrigin, MazeMap* rightMaze, const Vector2& rightOrigin)
	:leftMaze(leftMaze), rightMaze(rightMaze), leftOrigin(leftOrigin), rightOrigin(rightOrigin)
{
	// 어느쪽 미로 생성 안됐다면
	if (!leftMaze || !rightMaze) {
		return;
	}

	TileType portalTypes[] = {
		TileType::Portal1,
		TileType::Portal2,
		TileType::Portal3
	};

	for (TileType portalType : portalTypes) {
		Vector2 leftPortalPosition;
		Vector2 rightPortalPosition;

		if (leftMaze->randomPathPosition(leftPortalPosition)) {
			leftMaze->SetTile(leftPortalPosition, portalType);
		}

		if (rightMaze->randomPathPosition(rightPortalPosition)) {
			rightMaze->SetTile(rightPortalPosition, portalType);
		}
	}
}

bool PortalActor::PortalDestination(MazeMap* currentMaze, TileType portalType, MazeMap*& outMaze, Vector2& outOrigin, Vector2& outPosition)
{
	// 타일 유형 확인
	if (portalType != TileType::Portal1 &&
		portalType != TileType::Portal2 &&
		portalType != TileType::Portal3)
	{
		return false;
	}

	// 위치 이동
		if (currentMaze == leftMaze) {
			if (!rightMaze->TilePosition(portalType, outPosition)) {
				return false;
			}
			outMaze = rightMaze;
			outOrigin = rightOrigin;

			return true;
		}
	if (currentMaze == rightMaze) {
		if (!leftMaze->TilePosition(portalType, outPosition)) {
			return false;
		}
		outMaze = leftMaze;
		outOrigin = leftOrigin;

		return true;
	}
	return false;

}



