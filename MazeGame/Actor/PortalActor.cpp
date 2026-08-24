#include "PortalActor.h"

#include <Actor/Player.h>
#include <Render/Renderer.h>

PortalActor::PortalActor(
	const std::shared_ptr<Player>& player,
	MazeMap* leftMaze,
	const Vector2& leftOrigin,
	MazeMap* rightMaze,
	const Vector2& rightOrigin)
	: player(player),
	leftMaze(leftMaze),
	rightMaze(rightMaze),
	leftOrigin(leftOrigin),
	rightOrigin(rightOrigin)
{
	sortingOrder = 5;

	if (!leftMaze || !rightMaze)
	{
		return;
	}

	TileType portalTypes[] =
	{
		TileType::Portal1,
		TileType::Portal2,
		TileType::Portal3
	};

	// 각각의 미로에서 생성된 포탈 위치
	std::vector<Vector2> leftPortalPositions;
	std::vector<Vector2> rightPortalPositions;

	for (TileType portalType : portalTypes)
	{
		Vector2 leftPosition;
		Vector2 rightPosition;

		// 왼쪽 포탈 생성
		if (!CreatePortal(
			leftMaze,
			portalType,
			leftPortalPositions,
			leftPosition))
		{
			continue;
		}

		// 오른쪽 포탈 생성
		if (!CreatePortal(
			rightMaze,
			portalType,
			rightPortalPositions,
			rightPosition))
		{
			// 오른쪽 생성에 실패했다면
			// 왼쪽에 생성했던 포탈도 원상복구
			leftMaze->SetTile(
				leftPosition,
				TileType::Path
			);

			leftPortalPositions.pop_back();

			continue;
		}

		PortalPair pair;

		pair.type = portalType;
		pair.leftPosition = leftPosition;
		pair.rightPosition = rightPosition;

		portalPairs.emplace_back(pair);
	}
}

void PortalActor::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	std::shared_ptr<Player> targetPlayer =
		player.lock();

	if (!targetPlayer)
	{
		return;
	}

	MazeMap* currentMaze =
		targetPlayer->GetMaze();

	if (!currentMaze)
	{
		return;
	}

	Vector2 currentPosition =
		targetPlayer->GetMazePosition();

	TileType currentTile =
		currentMaze->GetTile(
			currentPosition
		);

	bool isPortal =
		currentTile == TileType::Portal1 ||
		currentTile == TileType::Portal2 ||
		currentTile == TileType::Portal3;

	// 포탈에서 빠져나왔다면
	// 다시 포탈 사용 가능
	if (!isPortal)
	{
		portalLocked = false;
		return;
	}

	// 순간이동 직후 반대편 포탈에서
	// 바로 재발동하는 것을 막는다.
	if (portalLocked)
	{
		return;
	}

	MazeMap* destinationMaze = nullptr;

	Vector2 destinationOrigin =
		Vector2::Zero;

	Vector2 destinationPosition =
		Vector2::Zero;

	if (!PortalDestination(
		currentMaze,
		currentTile,
		destinationMaze,
		destinationOrigin,
		destinationPosition))
	{
		return;
	}

	targetPlayer->TeleportTo(
		destinationMaze,
		destinationOrigin,
		destinationPosition
	);

	portalLocked = true;
}

void PortalActor::Draw()
{
	if (!IsActive())
	{
		return;
	}

	for (const PortalPair& pair : portalPairs)
	{
		// 왼쪽 미로 포탈
		Renderer::Get().Submit(
			GetPortalImage(pair.type),
			leftOrigin + pair.leftPosition,
			GetPortalColor(pair.type),
			sortingOrder
		);

		// 오른쪽 미로 포탈
		Renderer::Get().Submit(
			GetPortalImage(pair.type),
			rightOrigin + pair.rightPosition,
			GetPortalColor(pair.type),
			sortingOrder
		);
	}
}

bool PortalActor::CreatePortal(
	MazeMap* maze,
	TileType portalType,
	std::vector<Vector2>& portalPositions,
	Vector2& outPosition)
{
	if (!maze)
	{
		return false;
	}

	// 포탈끼리 최소 거리
	const int minDistance = 10;

	const int minDistanceSquared =
		minDistance * minDistance;

	// 무한 반복 방지
	const int maxAttempts = 1000;

	for (
		int attempt = 0;
		attempt < maxAttempts;
		++attempt)
	{
		Vector2 newPosition;

		if (!maze->randomPathPosition(
			newPosition))
		{
			return false;
		}

		bool isValidPosition = true;

		for (
			const Vector2& portalPosition
			: portalPositions)
		{
			int deltaX =
				newPosition.x -
				portalPosition.x;

			int deltaY =
				newPosition.y -
				portalPosition.y;

			int distanceSquared =
				deltaX * deltaX +
				deltaY * deltaY;

			if (
				distanceSquared <
				minDistanceSquared)
			{
				isValidPosition = false;
				break;
			}
		}

		if (!isValidPosition)
		{
			continue;
		}

		maze->SetTile(
			newPosition,
			portalType
		);

		portalPositions.emplace_back(
			newPosition
		);

		outPosition = newPosition;

		return true;
	}

	return false;
}

bool PortalActor::PortalDestination(
	MazeMap* currentMaze,
	TileType portalType,
	MazeMap*& outMaze,
	Vector2& outOrigin,
	Vector2& outPosition) const
{
	for (const PortalPair& pair : portalPairs)
	{
		if (pair.type != portalType)
		{
			continue;
		}

		// 왼쪽 → 오른쪽
		if (currentMaze == leftMaze)
		{
			outMaze = rightMaze;
			outOrigin = rightOrigin;
			outPosition =
				pair.rightPosition;

			return true;
		}

		// 오른쪽 → 왼쪽
		if (currentMaze == rightMaze)
		{
			outMaze = leftMaze;
			outOrigin = leftOrigin;
			outPosition =
				pair.leftPosition;

			return true;
		}
	}

	return false;
}

std::wstring PortalActor::GetPortalImage(
	TileType portalType) const
{
	switch (portalType)
	{
	case TileType::Portal1:
		return L"□";

	case TileType::Portal2:
		return L"◎";

	case TileType::Portal3:
		return L"⊙";
	}

	return L"";
}

Color PortalActor::GetPortalColor(
	TileType portalType) const
{
	switch (portalType)
	{
	case TileType::Portal1:
	case TileType::Portal2:
	case TileType::Portal3:
		return Color::Purple;
	}

	return Color::White;
}