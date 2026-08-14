#pragma once
#include <Level/Level.h>

using namespace Craft;
class FailedLevel : public Level
{
	TYPE_DECLARATIONS(FailedLevel, Level)
		
public:
	FailedLevel() = default;
	virtual ~FailedLevel() = default;

	virtual void Tick(float deltaTime) override;
	virtual void Draw() override;
};

