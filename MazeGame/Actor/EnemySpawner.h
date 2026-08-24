#pragma once
#include <Actor/Actor.h>
#include <memory>

using namespace Craft;

class EnemyActor;
class Player;

class EnemySpawner : public Actor
{
	TYPE_DECLARATIONS(EnemySpawner, Actor)

public:
	EnemySpawner(
		const Vector2& leftTop,
		const Vector2& rightBottom,
		const std::shared_ptr<Player>& target
	);

	std::shared_ptr<EnemyActor>
		SpawnEnemy();

private:
	Vector2 RandomPosition();

private:
	Vector2 leftTop =
		Vector2::Zero;

	Vector2 rightBottom =
		Vector2::Zero;

	// 새로 생성하는 Enemy에게 전달할 Player
	std::weak_ptr<Player> target;
};