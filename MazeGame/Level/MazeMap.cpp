#include "MazeMap.h"
#include <Util/Util.h>

#include <algorithm>

using namespace Craft;
	MazeMap::MazeMap(int width, int height)
		: width(width), height(height), tiles(
			height, std::vector<TileType>(width, TileType::Wall)
		)
	{
	}

	void MazeMap::Generate()
	{
		// 모든 타일을 벽으로 초기화
		for (auto& row : tiles) {
			for (auto& tile : row) {
				tile = TileType::Wall;
			}
		}
		
		GenerateDFS(Vector2(1, 1));
	}

	bool MazeMap::IsInside(const Vector2& position) const
	{
		return
			position.x >= 0 &&
			position.x < width &&
			position.y >= 0 &&
			position.y < height;
		// position 좌표가 미로 범위 안에 있는지 검사
	}

	bool MazeMap::IsWalkable(const Vector2& position) const
	{
		if (!IsInside(position)) {
			return false;
		}

		return GetTile(position) != TileType::Wall;
	}

	TileType MazeMap::GetTile(const Vector2& position) const
	{
		return tiles[position.y][position.x];
	}

	void MazeMap::SetTile(const Vector2& position, TileType type)
	{
		tiles[position.y][position.x] = type;
	}

	bool Craft::MazeMap::randomPathPosition(Vector2& outPosition)
	{
		while (true) {
			int x = Util::RandomRange(1, width - 2); // (1,0)부터 
			int y = Util::RandomRange(1, height - 2); // (0,1)부터 

			Vector2 randomPosition(x, y);

			// 랜덤 위치에 길인지 여부 확인
			if (GetTile(randomPosition) != TileType::Path) {
				continue;
			}

			outPosition = randomPosition;
			return true;
		}	
	}

	bool Craft::MazeMap::TilePosition(TileType type, Vector2& outPosition)
	{
		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				Vector2 position(x, y);
				if (GetTile(position) == type) {
					outPosition = position;
					return true;
				}
			}
		}

		return false;
	}

	void MazeMap::GenerateDFS(const Vector2& position)
	{
		SetTile(position, TileType::Path);

		// 2칸씩 네 가지 방향
		std::vector<Vector2> direction = {
			Vector2(0,-2),
			Vector2(0,2),
			Vector2(-2,0),
			Vector2(2,0)
		};
		
		// 방향을 랜덤으로 섞는다
		std::shuffle(
			direction.begin(),
			direction.end(),
			Util::GetRandomEngine());

		for (const Vector2& direction : direction) {
			Vector2 nextPosition = position + direction;

			// 맵 밖을 벗어나지 않도록 검사
			if (!IsInside(nextPosition)) {
				continue;
			}

			// 이미 생성된 칸인지 여부 검사
			if (GetTile(nextPosition) != TileType::Wall) {
				continue;
			}

			Vector2 betweenPosition(
				position.x + direction.x / 2,
				position.y + direction.y / 2
			);

			SetTile(betweenPosition, TileType::Path);

			SetTile(nextPosition, TileType::Path);

			GenerateDFS(nextPosition);
		}
	}

