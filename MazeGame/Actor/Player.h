#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;

class Player : public Actor
{
	TYPE_DECLARATIONS(Player, Actor)

public:
	Player(
		MazeMap* maze,
		const Vector2& mazeOrigin,
		const Vector2& mazePosition
	);

	inline MazeMap* GetMaze() const
	{
		return maze;
	}

	inline Vector2 GetMazePosition() const
	{
		return mazePosition;
	}

	inline bool HasKey() const
	{
		return hasKey;
	}

	// 열쇠 획득
	void AcquireKey();

	// 포탈을 통한 순간이동
	void TeleportTo(
		MazeMap* newMaze,
		const Vector2& newOrigin,
		const Vector2& newPosition
	);

private:
	virtual void Tick(float deltaTime) override;

	// 실제 이동
	bool Move(const Vector2& direction);

	// 해당 방향으로 이동 가능한지 확인
	bool CanMove(const Vector2& direction) const;

private:
	// 현재 플레이어가 속한 미로
	MazeMap* maze = nullptr;

	// 현재 미로의 화면 시작 위치
	Vector2 mazeOrigin = Vector2::Zero;

	// 미로 내부 좌표
	Vector2 mazePosition = Vector2::Zero;

	// 현재 이동 방향
	Vector2 moveDirection = Vector2::Zero;

	// 입력으로 요청된 이동 방향
	Vector2 requestedDirection = Vector2::Zero;

	// 이동 시간
	float moveTimer = 0.0f;

	// 한 칸 이동 간격
	float moveInterval = 0.1f;

	// 열쇠 보유 여부
	bool hasKey = false;
};