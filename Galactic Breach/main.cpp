#include <raylib.h>



int main() {

	const int screenHeight = 500;
	const int screenWidth = 700;

	SetTargetFPS(60);


	InitWindow(screenWidth, screenHeight, "GalacticBreach");

	Texture2D player = LoadTexture("Assets/player_b_m.png");

	Texture2D background = LoadTexture("Assets/BG.png");

	int playerX = (screenWidth / 2) - (player.width / 2);
		int playerY = (screenHeight / 2) - (player.height / 2);
	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);
		DrawTexture(player, playerX, playerY, WHITE);


		EndDrawing();
	}

	UnloadTexture(background);
	UnloadTexture(player);



	return 0;
}