#include <raylib.h>



int main() {

	SetTargetFPS(60);


	InitWindow(600, 800, "GalacticBreach");

	Texture2D player = LoadTexture("Assets/player_b_m.png");

	Texture2D background = LoadTexture("Assets/BG.png");
	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);
		DrawTexture(player, 500, 400, WHITE);


		EndDrawing();
	}

	UnloadTexture(background);
	UnloadTexture(player);



	return 0;
}