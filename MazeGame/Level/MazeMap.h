#pragma once
#include <Level/Level.h>
#include <Math/Vector2.h>
#include <vector>

// 레벨을 생성하기 전 미로의 정보를 관리 및 생성하는 클래스
namespace Craft {
	enum class TileType {
		Wall,
		Path,
		Portal1,
		Portal2,
		Portal3,
		Exit,
		Key
	};
	class MazeMap
	{
	public:
		MazeMap(int width, int height);

		// 미로 생성
		void Generate();

		// 미로의 기본 크기 값
		inline int GetWidth() const {
			return width;
		}
		inline int GetHeight() const {
			return height;
		}

		bool IsInside(const Vector2& position) const;

		// Player가 갈 수 있는지 확인
		bool IsWalkable(const Vector2& position) const;

		// 좌표에 무슨 타일인지 가져오는 함수
		TileType GetTile(const Vector2& position) const;

		// 미로 생성 시 좌표를 가져오는 함수
		void SetTile(const Vector2& position, TileType type);

		// 랜덤 위치 값 판단 
		bool randomPathPosition(Vector2& outPosition);

		bool TilePosition(TileType type, Vector2& outPosition);

	private:
		int width = 0;
		int height = 0;

		// 미로 생성 시 2줄(위-아래, 좌-우)로 생성되야 하기 때문에
		// 2중 벡터로 생성
		std::vector<std::vector<TileType>> tiles;

	private:
		// 벽 뚫기 함수
		void GenerateDFS(const Vector2& position);
	};
}

