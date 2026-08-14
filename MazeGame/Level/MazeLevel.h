#pragma once
#include <Level/Level.h>
#include "MazeMap.h"
#include <Game/Timer.h>

class EnemyActor;
class EnemySpawner;
class KeyActor;
class Player;
using namespace Craft;
	class MazeLevel : public Level
	{
		TYPE_DECLARATIONS(MazeLevel, Level)

	public:
		MazeLevel();
		virtual ~MazeLevel();

		virtual void OnInitialized() override;

		virtual void Tick(float deltaTime) override;

		inline std::shared_ptr<Player> GetPlayer() const { return player; }

	private:
		MazeMap leftMaze;
		MazeMap rightMaze;

		Vector2 leftOrigin = Vector2::Zero;
		Vector2 rightOrigin = Vector2::Zero;

		Timer timer;

		std::shared_ptr<Actor> timerText;
		std::shared_ptr<Player> player;
		std::shared_ptr<EnemyActor> enemy;
		std::shared_ptr<EnemySpawner> enemySpawner;
	};

