#include "FailedLevel.h"
#include <Level/MainMenuLevel.h>
#include <Engine/Engine.h>
#include <Input/Input.h>
#include <Render/Renderer.h>
#include <Math/Color.h>
#include <Math/Vector2.h>

using namespace Craft;

void FailedLevel::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	for (int keyCode = 0x00; keyCode < 256; ++keyCode) {
		if (!Input::Get().GetKeyDown(keyCode)) {
			continue;
		}

		Engine::Get().AddNewLevel<MainMenuLevel>();
		return;
	}
}

void FailedLevel::Draw()
{
	super::Draw();

	Renderer::Get().Submit(L"YOU DIE", Vector2(42, 13), Color::Red, 100);
}
