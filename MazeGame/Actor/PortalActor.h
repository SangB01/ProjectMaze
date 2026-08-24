#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>
#include <Math/Color.h>

#include <memory>
#include <vector>

using namespace Craft;

class Player;

class PortalActor : public Actor
{
	TYPE_DECLARATIONS(PortalActor, Actor)

private:
	// 서로 연결된 포탈 한 쌍
	struct PortalPair
	{
		TileType type = TileType::Portal1;

		Vector2 leftPosition =
			Vector2::Zero;

		Vector2 rightPosition =
			Vector2::Zero;
	};

public:
	PortalActor(
		const std::shared_ptr<Player>& player,
		MazeMap* leftMaze,
		const Vector2& leftOrigin,
		MazeMap* rightMaze,
		const Vector2& rightOrigin
	);

	virtual void Tick(
		float deltaTime
	) override;

	virtual void Draw() override;

private:
	// 미로에 포탈 하나 생성
	bool CreatePortal(
		MazeMap* maze,
		TileType portalType,
		std::vector<Vector2>& portalPositions,
		Vector2& outPosition
	);

	// 현재 포탈과 연결된 목적지 찾기
	bool PortalDestination(
		MazeMap* currentMaze,
		TileType portalType,
		MazeMap*& outMaze,
		Vector2& outOrigin,
		Vector2& outPosition
	) const;

	// 포탈 문자
	std::wstring GetPortalImage(
		TileType portalType
	) const;

	// 포탈 색상
	Color GetPortalColor(
		TileType portalType
	) const;

private:
	// 관찰할 플레이어
	std::weak_ptr<Player> player;

	MazeMap* leftMaze = nullptr;
	MazeMap* rightMaze = nullptr;

	Vector2 leftOrigin =
		Vector2::Zero;

	Vector2 rightOrigin =
		Vector2::Zero;

	// 생성된 포탈 정보
	std::vector<PortalPair> portalPairs;

	// 순간이동 직후 다시 포탈이 발동되는 것 방지
	bool portalLocked = false;
};