#pragma once
#include <Actor/Actor.h>
#include <Level/MazeMap.h>

using namespace Craft;

class Player : public Craft::Actor
{
	TYPE_DECLARATIONS(Player, Actor)

public:
	Player(
		MazeMap* maze,
		const Vector2& mazeOrigin,
		const Vector2& mazePosition
	);

	virtual ~Player();

	virtual void OnCollision(const std::shared_ptr<Actor>& other) override;

	inline MazeMap* GetMaze() const { return maze; }

	inline Vector2 GetMazePosition() const { return mazePosition; }

	inline bool HasKey() const{ return hasKey; }

	inline void SetHasKey(bool value) { hasKey = value; }


private:
	virtual void Tick(float deltaTime) override;

	// 방향키 입력 한 번당 한 칸 이동
	bool Move(const Vector2& direction);

	void PortalCheck();

private:
	// 현재 플레이어가 속한 미로
	MazeMap* maze = nullptr;

	// 미로가 화면에서 시작하는 위치
	Vector2 mazeOrigin = Vector2::Zero;

	// 미로 내부에서의 플레이어 위치
	Vector2 mazePosition = Vector2::Zero;

	bool hasKey = false;
};