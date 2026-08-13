#include "ExitActor.h"

#include <Actor/Player.h>
#include <Level/MazeLevel.h>
#include <Level/ClearLevel.h>
#include <Engine/Engine.h>

ExitActor::ExitActor(
    MazeMap* maze,
    const Vector2& mazeOrigin
)
    : super(
        L"T",
        Vector2::Zero,
        Color::Green
    ),
    maze(maze),
    mazeOrigin(mazeOrigin)
{
    sortingOrder = 5;

    if (!maze)
    {
        return;
    }

    if (!maze->randomPathPosition(mazePosition))
    {
        return;
    }

    SetPosition(mazeOrigin + mazePosition);
}

void ExitActor::Tick(float deltaTime)
{
    super::Tick(deltaTime);

    std::shared_ptr<MazeLevel> mazeLevel =
        Cast<MazeLevel>(GetOwner());

    if (!mazeLevel)
    {
        return;
    }

    std::shared_ptr<Player> player =
        mazeLevel->GetPlayer();

    if (!player)
    {
        return;
    }

    // 출구가 있는 미로와
    // 플레이어가 있는 미로가 다른 경우
    if (player->GetMaze() != maze)
    {
        return;
    }

    // 열쇠가 없는 경우
    if (!player->HasKey())
    {
        return;
    }

    // 플레이어가 출구 위치에 도착하지 않은 경우
    if (player->GetMazePosition() != mazePosition)
    {
        return;
    }

    // 모든 클리어 조건 만족
    Engine::Get().AddNewLevel<ClearLevel>();
}