#include <raylib.h>

int main() {

	struct Bullet
	{
		float x;
		float y;
		bool activated;
	};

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
	Texture2D bullet = LoadTexture("Assets/vulcan_2.png");

	const int MAXIUMUM_BULLETS = 50;
	Bullet bullets[MAXIUMUM_BULLETS] = { 0 };
	float bulletSpeed = 400.0f;
	float fireTimer = 0.0f;
	float fireRate = 0.15f; // Time in seconds between shots when holding Space

	Texture2D ship = player;

	// Start centered horizontally, near the bottom of the screen
	float playerX = (screenWidth / 2.0f) - (player.width / 2.0f);
	float playerY = screenHeight - player.height - 50.0f;
	float speed = 150.0f;
	float timer = 0.0f;

	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();
		fireTimer += dt;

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

		// Fire a bullet when holding Spacebar
		if (IsKeyDown(KEY_SPACE) && fireTimer >= fireRate)
		{
			for (int i = 0; i < MAXIUMUM_BULLETS; i++)
			{
				if (!bullets[i].activated)
				{
					bullets[i].activated = true;
					bullets[i].x = playerX + (ship.width / 2.0f) - (bullet.width / 2.0f);
					bullets[i].y = playerY;
					fireTimer = 0.0f;
					break;
				}
			}
		}

		// Move active bullets upward
		for (int i = 0; i < MAXIUMUM_BULLETS; i++)
		{
			if (bullets[i].activated)
			{
				bullets[i].y -= bulletSpeed * dt;

				if (bullets[i].y < -bullet.height)
				{
					bullets[i].activated = false;
				}
			}
		}

		BeginDrawing();
		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);

		// Draw active bullets
		for (int i = 0; i < MAXIUMUM_BULLETS; i++)
		{
			if (bullets[i].activated)
			{
				DrawTexture(bullet, (int)bullets[i].x, (int)bullets[i].y, WHITE);
			}
		}

		DrawTexture(ship, (int)playerX, (int)playerY, WHITE);

		EndDrawing();
	}

	UnloadTexture(bullet);
	UnloadTexture(background);
	UnloadTexture(player);
	UnloadTexture(playermovefullyleft);
	UnloadTexture(playermoveslightlyleft);
	UnloadTexture(playermoverightslightly);
	UnloadTexture(playermoverightfully);
	CloseWindow();

	return 0;
}