#include "EnemyActor.h"
#include <Actor/Player.h>

#include <cstdlib>

using namespace Craft;

EnemyActor::EnemyActor(
	const Vector2& spawnPoint,
	const std::shared_ptr<Player>& target)
	: super(
		L">oDo<",
		spawnPoint,
		Color::Red
	),
	target(target)
{
	sortingOrder = 20;
}

void EnemyActor::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	moveTimer += deltaTime;

	const float moveInterval =
		1.0f / moveSpeed;

	if (moveTimer < moveInterval)
	{
		return;
	}

	moveTimer -= moveInterval;

	FollowPlayer();
}

void EnemyActor::OnCollision(
	const std::shared_ptr<Actor>& other)
{
	super::OnCollision(other);

	std::shared_ptr<Player> player =
		Cast<Player>(other);

	if (!player)
	{
		return;
	}

	// Enemy가 FailedLevel을 직접 만들지 않음
	hasHitPlayer = true;
}

void EnemyActor::FollowPlayer()
{
	std::shared_ptr<Player> player =
		target.lock();

	if (!player)
	{
		return;
	}

	Vector2 currentPosition =
		GetPosition();

	Vector2 playerPosition =
		player->GetPosition();

	int xDistance =
		playerPosition.x -
		currentPosition.x;

	int yDistance =
		playerPosition.y -
		currentPosition.y;

	// X 거리가 더 멀다면 X 방향 이동
	if (
		std::abs(xDistance) >
		std::abs(yDistance))
	{
		if (xDistance > 0)
		{
			++currentPosition.x;
		}
		else if (xDistance < 0)
		{
			--currentPosition.x;
		}
	}

	// Y 거리가 더 멀다면 Y 방향 이동
	else
	{
		if (yDistance > 0)
		{
			++currentPosition.y;
		}
		else if (yDistance < 0)
		{
			--currentPosition.y;
		}
	}

	SetPosition(currentPosition);
}