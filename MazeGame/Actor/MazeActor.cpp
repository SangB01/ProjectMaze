#include "MazeActor.h"
#include <Render/Renderer.h>
#include <Math/Color.h>
#include <string>

	MazeActor::MazeActor(MazeMap* maze, const Vector2& position)
		:super(L"", position, Color::DarkGray), maze(maze)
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
			return L'▓';

		case TileType::Path:
			return L'·';
		}

		return L' ';
	}
