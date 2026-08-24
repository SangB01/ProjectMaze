#include "EnemySpawner.h"

#include <Actor/EnemyActor.h>
#include <Actor/Player.h>
#include <Level/Level.h>
#include <Util/Util.h>

using namespace Craft;

EnemySpawner::EnemySpawner(
	const Vector2& leftTop,
	const Vector2& rightBottom,
	const std::shared_ptr<Player>& target)
	: leftTop(leftTop),
	rightBottom(rightBottom),
	target(target)
{
}

std::shared_ptr<EnemyActor>
EnemySpawner::SpawnEnemy()
{
	std::shared_ptr<Level> owner =
		GetOwner();

	std::shared_ptr<Player> player =
		target.lock();

	if (!owner || !player)
	{
		return nullptr;
	}

	Vector2 spawnPosition =
		RandomPosition();

	return owner->SpawnActor<EnemyActor>(
		spawnPosition,
		player
	);
}

Vector2 EnemySpawner::RandomPosition()
{
	const int distance = 2;

	const int left =
		leftTop.x - distance;

	const int right =
		rightBottom.x + distance;

	const int top =
		leftTop.y - distance;

	const int bottom =
		rightBottom.y + distance;

	int side =
		Util::RandomRange(0, 3);

	switch (side)
	{
	case 0:
		return Vector2(
			Util::RandomRange(
				left,
				right
			),
			top
		);

	case 1:
		return Vector2(
			Util::RandomRange(
				left,
				right
			),
			bottom
		);

	case 2:
		return Vector2(
			left,
			Util::RandomRange(
				top,
				bottom
			)
		);

	case 3:
		return Vector2(
			right,
			Util::RandomRange(
				top,
				bottom
			)
		);
	}

	return Vector2::Zero;
}