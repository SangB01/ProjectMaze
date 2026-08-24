#include "KeyActor.h"
#include <Actor/Player.h>

KeyActor::KeyActor(
	MazeMap* maze,
	const Vector2& mazeOrigin)
	: super(
		L"⚿",
		Vector2::Zero,
		Color::Green
	)
{
	sortingOrder = 5;

	if (!maze)
	{
		return;
	}

	Vector2 spawnPosition;

	if (!maze->randomPathPosition(
		spawnPosition))
	{
		return;
	}

	SetPosition(
		mazeOrigin + spawnPosition
	);
}

void KeyActor::OnCollision(
	const std::shared_ptr<Actor>& other)
{
	super::OnCollision(other);

	std::shared_ptr<Player> player =
		Cast<Player>(other);

	if (!player)
	{
		return;
	}

	player->AcquireKey();

	Destroy();
}