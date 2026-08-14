#include "EnemySpawner.h"
#include <Actor/EnemyActor.h>
#include <Level/Level.h>
#include <Util/Util.h>

using namespace Craft;
EnemySpawner::EnemySpawner(const Vector2& leftTop,const Vector2& rightBottom)
    :leftTop(leftTop), rightBottom(rightBottom)
{
}

std::shared_ptr<EnemyActor> EnemySpawner::SpawnEnemy()
{
    std::shared_ptr<Level> owner = GetOwner();

    if (!owner) {
        return nullptr;
    }

    Vector2 spawnPosition = randomPosition();

    return owner->SpawnActor<EnemyActor>(spawnPosition);
}

Vector2 EnemySpawner::randomPosition()
{
    // 미로와 거리
    const int dis = 2;

    const int left = leftTop.x - dis;
    const int right = rightBottom.x + dis;
    const int top = leftTop.y - dis;
    const int bottom = rightBottom.y + dis;

    int side = Util::RandomRange(0, 3); // 각 방향을 숫자화

    switch (side) {
    case 0:
        return Vector2(Util::RandomRange(left, right), top);
    case 1:
        return Vector2(Util::RandomRange(left, right), bottom);
    case 2:
        return Vector2(left,Util::RandomRange(top, bottom));
    case 3:
        return Vector2(right, Util::RandomRange(top, bottom));
    }
    return Vector2::Zero;

}
