#pragma once
#include <Level/Level.h>
#include "MazeMap.h"

namespace Craft {

	class MazeLevel : public Craft::Level
	{
		TYPE_DECLARATIONS(MazeLevel, Level)
	
	public:
		MazeLevel();
		virtual ~MazeLevel();

		virtual void OnInitialized() override;

	private:
		MazeMap leftMaze;
		MazeMap rightMaze;
	
	};

}