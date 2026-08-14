#pragma once
#include <Actor/Actor.h>

class EnemyActor;
using namespace Craft;
class EnemySpawner : public Craft::Actor
{
	TYPE_DECLARATIONS(EnemySpawner, Actor)

public:
	EnemySpawner(const Vector2& leftTop,const Vector2& rightBottom);

	std::shared_ptr<EnemyActor> SpawnEnemy();

private:
	Vector2 randomPosition();

private:
	Vector2 leftTop = Vector2::Zero;
	Vector2 rightBottom = Vector2::Zero;
	

};

