#include <raylib.h>

int main() {
	const int screenHeight = 500;
	const int screenWidth = 700;

	InitWindow(screenWidth, screenHeight, "GalacticBreach");
	SetTargetFPS(60);

	Texture2D player = LoadTexture("Assets/player_b_m.png");
	Texture2D playermoveslightlyleft = LoadTexture("Assets/player_b_l1.png");
	Texture2D playermovefullyleft = LoadTexture("Assets/player_b_l2.png");
	Texture2D playermoverightslightly = LoadTexture("Assets/player_b_r1.png");
	Texture2D playermoverightfully = LoadTexture("Assets/player_b_r2.png");
	Texture2D background = LoadTexture("Assets/BG.png");

	Texture2D ship = player;

	// Start centered horizontally, near the bottom of the screen
	float playerX = (screenWidth / 2.0f) - (player.width / 2.0f);
	float playerY = screenHeight - player.height - 50.0f;
	float speed = 250.0f;
	float timer = 0.0f;

	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();

		// Up and down movement (W / S)
		if (IsKeyDown(KEY_W)) playerY -= speed * dt;
		if (IsKeyDown(KEY_S)) playerY += speed * dt;

		// Left and right movement + banking sprites (A / D)
		if (IsKeyDown(KEY_A) && !IsKeyDown(KEY_D)) {
			playerX -= speed * dt;
			timer += dt;
			ship = (timer > 0.15f) ? playermovefullyleft : playermoveslightlyleft;
		}
		else if (IsKeyDown(KEY_D) && !IsKeyDown(KEY_A)) {
			playerX += speed * dt;
			timer += dt;
			ship = (timer > 0.15f) ? playermoverightfully : playermoverightslightly;
		}
		else {
			timer = 0.0f;
			ship = player;
		}

		// Keep the ship from flying off the screen edges
		if (playerX < 0) playerX = 0;
		if (playerX > screenWidth - ship.width) playerX = screenWidth - ship.width;
		if (playerY < 0) playerY = 0;
		if (playerY > screenHeight - ship.height) playerY = screenHeight - ship.height;

		BeginDrawing();
		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);
		DrawTexture(ship, (int)playerX, (int)playerY, WHITE);

		EndDrawing();
	}

	UnloadTexture(background);
	UnloadTexture(player);
	UnloadTexture(playermovefullyleft);
	UnloadTexture(playermoveslightlyleft);
	UnloadTexture(playermoverightslightly);
	UnloadTexture(playermoverightfully);
	CloseWindow();

	return 0;
}