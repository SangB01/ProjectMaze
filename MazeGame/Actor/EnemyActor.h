#pragma once
#include <Actor/Actor.h>
#include <memory>

using namespace Craft;

class Player;

class EnemyActor : public Actor
{
	TYPE_DECLARATIONS(EnemyActor, Actor)

public:
	EnemyActor(
		const Vector2& spawnPoint,
		const std::shared_ptr<Player>& target
	);

	virtual void Tick(
		float deltaTime
	) override;

	virtual void OnCollision(
		const std::shared_ptr<Actor>& other
	) override;

	inline bool HasHitPlayer() const
	{
		return hasHitPlayer;
	}

private:
	void FollowPlayer();

private:
	// 추적 대상
	std::weak_ptr<Player> target;

	float moveSpeed = 4.5f;
	float moveTimer = 0.0f;

	// 플레이어 충돌 여부
	bool hasHitPlayer = false;
};