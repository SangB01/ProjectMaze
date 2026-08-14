#include "EnemyActor.h"
#include <Actor/Player.h>
#include <Level/MazeLevel.h>
#include <Level/FailedLevel.h>
#include <Engine/Engine.h>

using namespace Craft;
EnemyActor::EnemyActor(const Vector2& spawnPoint)
	:super(L">oDo<", spawnPoint, Color::Red)
{
	sortingOrder = 20;
}

void EnemyActor::Tick(float deltaTime)
{
	super::Tick(deltaTime);
	moveTimer += deltaTime;

	const float moveInterval = 1.0f / moveSpeed;

	if (moveTimer < moveInterval) {
		return;
	}

	moveTimer -= moveInterval;

	FollowPlayer();
}

void EnemyActor::OnCollision(const std::shared_ptr<Actor>& other)
{
	super::OnCollision(other);

	std::shared_ptr<Player> player = Cast<Player>(other);

	if (!player) { return; }
	Engine::Get().AddNewLevel<FailedLevel>();
}

void EnemyActor::FollowPlayer()
{
	std::shared_ptr<MazeLevel> mazeLevel = Cast<MazeLevel>(GetOwner());

	if (!mazeLevel) {
		return;
	}

	std::shared_ptr<Player> player = mazeLevel->GetPlayer();

	if (!player) {
		return;
	}

	// enemy 실제 좌표
	Vector2 currentPosition = GetPosition();

	// player 실제 좌표
	Vector2 playerPosition = player->GetPosition();

	// 
	int xDis = playerPosition.x - currentPosition.x;
	int yDis = playerPosition.y - currentPosition.y;

	// 먼 거리 계산 abs - 절대값 처리
	if (std::abs(xDis) > std::abs(yDis)) {
		if (xDis > 0) {
			currentPosition.x++;
		}
		else if (xDis < 0) {
			currentPosition.x--;
		}
	}
	else {
		if(yDis > 0){
			currentPosition.y++;
		}
		else if (yDis < 0) {
			currentPosition.y--;
		}
	}
	SetPosition(currentPosition);

}
