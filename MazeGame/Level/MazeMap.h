#pragma once

#include <Math/Vector2.h>
#include <vector>

namespace Craft
{
	enum class TileType
	{
		Wall,
		Path,

		Portal1,
		Portal2,
		Portal3,
	};

	class MazeMap
	{
	public:
		MazeMap(
			int width,
			int height
		);

		// 미로 생성
		void Generate();

		inline int GetWidth() const
		{
			return width;
		}

		inline int GetHeight() const
		{
			return height;
		}

		// 미로 내부인지 확인
		bool IsInside(
			const Vector2& position
		) const;

		// 이동 가능한 위치인지 확인
		bool IsWalkable(
			const Vector2& position
		) const;

		// 해당 위치의 타일 반환
		TileType GetTile(
			const Vector2& position
		) const;

		// 해당 위치의 타일 변경
		void SetTile(
			const Vector2& position,
			TileType type
		);

		// 랜덤한 Path 위치 반환
		bool randomPathPosition(
			Vector2& outPosition
		);

	private:
		// DFS 미로 생성
		void GenerateDFS(
			const Vector2& position
		);

	private:
		int width = 0;
		int height = 0;

		std::vector<
			std::vector<TileType>
		> tiles;
	};
}