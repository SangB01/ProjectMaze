#include "Player.h"
#include <Input/Input.h>

using namespace Craft;

Player::Player(
	MazeMap* maze,
	const Vector2& mazeOrigin,
	const Vector2& mazePosition)
	: super(
		L"●",
		mazeOrigin + mazePosition,
		Color::Green
	),
	maze(maze),
	mazeOrigin(mazeOrigin),
	mazePosition(mazePosition)
{
	sortingOrder = 10;
}

void Player::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	if (Input::Get().GetKeyDown(VK_RIGHT))
	{
		requestedDirection = Vector2(1, 0);
	}

	if (Input::Get().GetKeyDown(VK_LEFT))
	{
		requestedDirection = Vector2(-1, 0);
	}

	if (Input::Get().GetKeyDown(VK_UP))
	{
		requestedDirection = Vector2(0, -1);
	}

	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		requestedDirection = Vector2(0, 1);
	}

	moveTimer += deltaTime;

	if (moveTimer < moveInterval)
	{
		return;
	}

	moveTimer -= moveInterval;

	// 요청 방향으로 방향 전환이 가능하다면 전환
	if (requestedDirection != Vector2::Zero)
	{
		if (CanMove(requestedDirection))
		{
			moveDirection = requestedDirection;
		}
	}

	if (moveDirection == Vector2::Zero)
	{
		return;
	}

	// 진행 방향이 막혔다면 정지
	if (!Move(moveDirection))
	{
		moveDirection = Vector2::Zero;
	}
}

bool Player::Move(const Vector2& direction)
{
	if (!maze)
	{
		return false;
	}

	Vector2 nextPosition =
		mazePosition + direction;

	if (!maze->IsWalkable(nextPosition))
	{
		return false;
	}

	mazePosition = nextPosition;

	SetPosition(
		mazeOrigin + mazePosition
	);

	return true;
}

bool Player::CanMove(
	const Vector2& direction) const
{
	if (!maze)
	{
		return false;
	}

	Vector2 nextPosition =
		mazePosition + direction;

	return maze->IsWalkable(nextPosition);
}

void Player::AcquireKey()
{
	hasKey = true;
}

void Player::TeleportTo(
	MazeMap* newMaze,
	const Vector2& newOrigin,
	const Vector2& newPosition)
{
	if (!newMaze)
	{
		return;
	}

	// 현재 미로 정보 변경
	maze = newMaze;
	mazeOrigin = newOrigin;
	mazePosition = newPosition;

	// 포탈 이동 후 자동 이동 정지
	moveDirection = Vector2::Zero;
	requestedDirection = Vector2::Zero;
	moveTimer = 0.0f;

	SetPosition(
		mazeOrigin + mazePosition
	);

	// 순간이동은 일반 이동이 아니므로
	// 이전 위치도 현재 위치로 맞춘다.
	// 그렇지 않으면 CollisionSystem이
	// 포탈 사이 전체 거리를 이동했다고 판단할 수 있음.
	SavePrevioussState();
}