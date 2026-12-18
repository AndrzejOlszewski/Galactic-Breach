#include <raylib.h>



int main() {

	SetTargetFPS(60);


	InitWindow(600, 800, "GalacticBreach");

	Texture2D background = LoadTexture("Assets/BG.png");
	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);


		EndDrawing();
	}

	UnloadTexture(background);



	return 0;
}