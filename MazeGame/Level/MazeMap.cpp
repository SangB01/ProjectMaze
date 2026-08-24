#include "MazeMap.h"

#include <Util/Util.h>

#include <algorithm>

using namespace Craft;

MazeMap::MazeMap(
	int width,
	int height)
	: width(width),
	height(height),
	tiles(
		height,
		std::vector<TileType>(
			width,
			TileType::Wall
		)
	)
{
}

void MazeMap::Generate()
{
	// 모든 타일 벽으로 초기화
	for (auto& row : tiles)
	{
		for (auto& tile : row)
		{
			tile =
				TileType::Wall;
		}
	}

	GenerateDFS(
		Vector2(1, 1)
	);
}

bool MazeMap::IsInside(
	const Vector2& position) const
{
	return
		position.x >= 0 &&
		position.x < width &&
		position.y >= 0 &&
		position.y < height;
}

bool MazeMap::IsWalkable(
	const Vector2& position) const
{
	if (!IsInside(position))
	{
		return false;
	}

	return
		GetTile(position) !=
		TileType::Wall;
}

TileType MazeMap::GetTile(
	const Vector2& position) const
{
	return tiles[
		position.y
	][
		position.x
	];
}

void MazeMap::SetTile(
	const Vector2& position,
	TileType type)
{
	if (!IsInside(position))
	{
		return;
	}

	tiles[
		position.y
	][
		position.x
	] = type;
}

bool MazeMap::randomPathPosition(
	Vector2& outPosition)
{
	while (true)
	{
		int x =
			Util::RandomRange(
				1,
				width - 2
			);

		int y =
			Util::RandomRange(
				1,
				height - 2
			);

		Vector2 randomPosition(
			x,
			y
		);

		if (
			GetTile(randomPosition) !=
			TileType::Path)
		{
			continue;
		}

		outPosition =
			randomPosition;

		return true;
	}
}

void MazeMap::GenerateDFS(
	const Vector2& position)
{
	SetTile(
		position,
		TileType::Path
	);

	// 두 칸 단위로 탐색
	std::vector<Vector2> directions =
	{
		Vector2(0, -2),
		Vector2(0, 2),
		Vector2(-2, 0),
		Vector2(2, 0)
	};

	std::shuffle(
		directions.begin(),
		directions.end(),
		Util::GetRandomEngine()
	);

	for (
		const Vector2& direction
		: directions)
	{
		Vector2 nextPosition =
			position + direction;

		// 미로 밖이면 제외
		if (!IsInside(nextPosition))
		{
			continue;
		}

		// 이미 방문한 위치면 제외
		if (
			GetTile(nextPosition) !=
			TileType::Wall)
		{
			continue;
		}

		// 현재 위치와 다음 위치 사이 벽
		Vector2 betweenPosition(
			position.x +
			direction.x / 2,

			position.y +
			direction.y / 2
		);

		SetTile(
			betweenPosition,
			TileType::Path
		);

		SetTile(
			nextPosition,
			TileType::Path
		);

		GenerateDFS(
			nextPosition
		);
	}
}