#pragma once
#include <Actor/Actor.h>
#include <Engine/Engine.h>

using namespace Craft;
class EnemyActor : public Actor
{
	TYPE_DECLARATIONS(EnemyActor, Actor)

public:
	EnemyActor(const Vector2& spawnPoint);

	virtual void Tick(float deltaTime);
	
	virtual void OnCollision(const std::shared_ptr<Actor>& other) override;

	void FollowPlayer();


private:
	float moveSpeed = 5.0f;

	float moveTimer = 0.0f;

};

