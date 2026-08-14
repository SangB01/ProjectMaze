#include "Player.h"
#include <Input/Input.h>
#include <Level/MazeLevel.h>
#include <Actor/EnemyActor.h>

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
	// 플레이어를 미로보다 앞에 렌더링
	sortingOrder = 10;
}

Player::~Player()
{
}

void Player::OnCollision(const std::shared_ptr<Actor>& other)
{
	if (other->IsTypeOf<EnemyActor>()) {
		
	}

}

void Player::Tick(float deltaTime)
{
	// 부모 Actor의 Tick 호출
	super::Tick(deltaTime);

	// 오른쪽
	if (Input::Get().GetKeyDown(VK_RIGHT))
	{
		Move(Vector2(1, 0));
	}

	// 왼쪽
	if (Input::Get().GetKeyDown(VK_LEFT))
	{
		Move(Vector2(-1, 0));
	}

	// 위
	if (Input::Get().GetKeyDown(VK_UP))
	{
		Move(Vector2(0, -1));
	}

	// 아래
	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		Move(Vector2(0, 1));
	}
}

bool Player::Move(const Vector2& direction)
{
	// 미로가 없으면 이동 불가능
	if (!maze)
	{
		return false;
	}

	// 이동하려는 다음 위치
	Vector2 nextPosition = mazePosition + direction;

	// 벽 또는 이동할 수 없는 위치라면 이동하지 않음
	if (!maze->IsWalkable(nextPosition))
	{
		return false;
	}

	// 미로 내부 좌표 변경
	mazePosition = nextPosition;

	// 실제 화면상의 Player 위치 변경
	SetPosition(mazeOrigin + mazePosition);

 	PortalCheck();

	return true;
}

void Player::PortalCheck()
{
	if (!maze) {
		return;
	}

	TileType currentTile = maze->GetTile(mazePosition);

	if (currentTile != TileType::Portal1 &&
		currentTile != TileType::Portal2 &&
		currentTile != TileType::Portal3) {
		return;
	}

	std::shared_ptr<MazeLevel> level = Cast<MazeLevel>(GetOwner());

	MazeMap* destinationMaze = nullptr;
	Vector2 destinationOrigin;
	Vector2 destinationPosition;
	
	if (!level->PortalDestination(maze, currentTile, destinationMaze, destinationOrigin, destinationPosition)) {
		return;
	}

	maze = destinationMaze;
	mazeOrigin = destinationOrigin;
	mazePosition = destinationPosition;

	SetPosition(mazeOrigin + mazePosition);
}
