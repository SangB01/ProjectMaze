#include "Player.h"
#include <Engine/Engine.h>
#include <Input/Input.h>
#include <Level/Level.h>

// 플레이어 생성
// 전제 - 1. 플레이어는 미로 내부에서 랜덤의 위치에서 생성된다.
//		- 2. 플레이어는 벽 또는 오브젝트 (출구, 포탈)과 같은 위치에 소환되면 안된다.
//		- 3. 플레이어는 방향키로 움직일 수 있다.
//		- 4. 플레이어는 오브젝트와 충돌이 되면 이벤트 함수가 호출된다.

using namespace Craft;
// mazePosition으로 미로 내부 좌표 받는다.
Player::Player(const Vector2& mazePosition)
{

}

void Player::Tick(float deltaTime)
{
	super::Tick(deltaTime);


}
