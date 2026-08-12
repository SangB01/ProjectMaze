#include "MazeActor.h"
#include <Render/Renderer.h>
#include <Math/Color.h>

namespace Craft {
	MazeActor::MazeActor(MazeMap* maze, const Vector2& position)
		:super(L"", position, Color::Yellow), maze(maze)
	{
	}
	MazeActor::~MazeActor()
	{
	}
	void MazeActor::Draw()
	{
		if (!IsActive() || !maze) {
			return;
		}

		for (int y = 0; y < maze->GetHeight(); ++y) {
			std::wstring row;
			for (int x = 0; x < maze->GetWidth(); ++x) {
				TileType tile = maze->GetTile(Vector2(x, y));

				row += TileToChar(tile);
			}

			Vector2 drawPosition(position.x, position.y + y);

			Renderer::Get().Submit(
				row,
				drawPosition,
				color,
				sortingOrder
			);
		}
	}
	wchar_t MazeActor::TileToChar(TileType type) const
	{
		switch (type) {
		case TileType::Wall:
			return L'█';

		case TileType::Path:
			return L' ';

		case TileType::Portal1:
			return L'O';

		case TileType::Portal2:
			return L'P';

		case TileType::Portal3:
			return L'B';

		case TileType::Exit:
			return L'T';
		}

		return L' ';
	}
}