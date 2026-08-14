#include "ClearLevel.h"
#include <Level/MainMenuLevel.h>
#include <Input/Input.h>
#include <Render/Renderer.h>
#include <Engine/Engine.h>

void ClearLevel::Tick(float deltaTime)
{
    super::Tick(deltaTime);

    // 모든 키 검사
    for (int keyCode = 0; keyCode < 256; ++keyCode)
    {
        // 아무 키나 새로 눌리면 게임 종료
        if (Input::Get().GetKeyDown(keyCode))
        {
            Engine::Get().AddNewLevel<MainMenuLevel>();
            return;
        }
    }
}

void ClearLevel::Draw()
{
    Renderer::Get().Submit(
        L"CLEAR!",
        Vector2(42, 13),
        Color::Yellow
    );
}