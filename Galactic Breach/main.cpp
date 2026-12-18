#include <raylib.h>


int main() {

	SetTargetFPS(60);


	InitWindow(600, 800, "GalacticBreach");

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);


		EndDrawing();
	}



	return 0;
}