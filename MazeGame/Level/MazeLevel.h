#pragma once
#include <Level/Level.h>
#include "MazeMap.h"

using namespace Craft;
	class MazeLevel : public Craft::Level
	{
		TYPE_DECLARATIONS(MazeLevel, Level)

	public:
		MazeLevel();
		virtual ~MazeLevel();

		virtual void OnInitialized() override;

		virtual void Tick(float deltaTime) override;

	private:
		MazeMap leftMaze;
		MazeMap rightMaze;

	};

