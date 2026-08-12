#include <Engine/Engine.h>
#include <Level/MazeLevel.h>


int main() {
	Craft::Engine engine;

	engine.AddNewLevel<Craft::MazeLevel>();
	engine.Run();

	return 0;
}