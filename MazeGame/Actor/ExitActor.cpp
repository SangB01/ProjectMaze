#include "ExitActor.h"
#include <Actor/Player.h>

ExitActor::ExitActor(
	MazeMap* maze,
	const Vector2& mazeOrigin)
	: super(
		L"✦",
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

void ExitActor::OnCollision(
	const std::shared_ptr<Actor>& other)
{
	super::OnCollision(other);

	std::shared_ptr<Player> player =
		Cast<Player>(other);

	if (!player)
	{
		return;
	}

	// 열쇠 없으면 탈출 불가능
	if (!player->HasKey())
	{
		return;
	}

	// ExitActor가 직접 ClearLevel을 띄우지 않는다.
	// 단순히 클리어 요청 상태만 만든다.
	clearRequested = true;
}