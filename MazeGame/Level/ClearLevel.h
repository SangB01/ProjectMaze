#pragma once

#include <Level/Level.h>

using namespace Craft;

class ClearLevel : public Level
{
    TYPE_DECLARATIONS(ClearLevel, Level)

public:
    ClearLevel() = default;
    virtual ~ClearLevel() = default;

    virtual void Tick(float deltaTime) override;
    virtual void Draw() override;
};