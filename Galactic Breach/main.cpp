#include <raylib.h>
#include <cmath>

int main() {

	struct Bullet
	{
		float x;
		float y;
		bool activated;
	};

	struct Enemy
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
	Texture2D enemyBulletTex = LoadTexture("Assets/plasma_1.png");

	// Enemy banking textures (exact match to player)
	Texture2D enemyMid = LoadTexture("Assets/enemy_1_r_m.png");
	Texture2D enemySlightlyLeft = LoadTexture("Assets/enemy_1_r_l1.png");
	Texture2D enemyFullyLeft = LoadTexture("Assets/enemy_1_r_l2.png");
	Texture2D enemySlightlyRight = LoadTexture("Assets/enemy_1_r_r1.png");
	Texture2D enemyFullyRight = LoadTexture("Assets/enemy_1_r_r2.png");

	Texture2D currentEnemyTex = enemyMid;

	const int MAXIMIUM_ENEMY_BULLETS = 35;
	Bullet enemyBullets[MAXIMIUM_ENEMY_BULLETS] = { 0 };
	float enemyBulletSpeed = 220.0f;
	float enemyFiretimer = 0.0f;
	float enemyFireRate = 1.2f;

	float MaxHP = 100.0f;
	float playerHP = 100.0f;

	const int MAXIUMUM_BULLETS = 50;
	Bullet bullets[MAXIUMUM_BULLETS] = { 0 };
	float bulletSpeed = 400.0f;
	float fireTimer = 0.0f;
	float fireRate = 0.15f;

	// Spawn a single enemy near the top-center of the screen
	Enemy enemy = {
		(screenWidth / 2.0f) - (enemyMid.width / 2.0f),
		40.0f,
		true
	};
	float enemySpeed = 60.0f;
	float enemyWaveTime = 0.0f;     // Controls smooth side-to-side patrol
	float enemyBankTimer = 0.0f;    // Matches player's 0.15s banking timer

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
		enemyFiretimer += dt;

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

		// Move enemy smoothly side-to-side & downward without leaving the screen
		if (enemy.activated)
		{
			float prevEnemyX = enemy.x;
			enemyWaveTime += dt * 0.9f; // Gentle side-to-side speed

			// Smoothly map sinf (-1 to 1) across the safe width of the screen
			float maxTravelX = (float)(screenWidth - currentEnemyTex.width);
			enemy.x = ((sinf(enemyWaveTime) + 1.0f) * 0.5f) * maxTravelX;

			// Extra safety clamp so it never leaves the screen
			if (enemy.x < 0) enemy.x = 0;
			if (enemy.x > maxTravelX) enemy.x = maxTravelX;

			float dx = enemy.x - prevEnemyX;

			// Exact same 3-state banking animation logic as the player ship
			if (dx < -0.20f) // Moving left
			{
				enemyBankTimer += dt;
				currentEnemyTex = (enemyBankTimer > 0.15f) ? enemyFullyLeft : enemySlightlyLeft;
			}
			else if (dx > 0.20f) // Moving right
			{
				enemyBankTimer += dt;
				currentEnemyTex = (enemyBankTimer > 0.15f) ? enemyFullyRight : enemySlightlyRight;
			}
			else // Leveling out at the turnarounds
			{
				enemyBankTimer = 0.0f;
				currentEnemyTex = enemyMid;
			}

			// Move downward and wrap back to the top if it reaches the bottom
			enemy.y += enemySpeed * dt;
			if (enemy.y > screenHeight)
			{
				enemy.y = -currentEnemyTex.height;
			}

			// Spawn enemy bullets
			if (enemyFiretimer >= enemyFireRate && enemy.y > 0)
			{
				for (int i = 0; i < MAXIMIUM_ENEMY_BULLETS; i++)
				{
					if (!enemyBullets[i].activated)
					{
						enemyBullets[i].activated = true;
						enemyBullets[i].x = enemy.x + (currentEnemyTex.width / 2.0f) - (enemyBulletTex.width / 2.0f);
						enemyBullets[i].y = enemy.y + currentEnemyTex.height;
						enemyFiretimer = 0.0f;
						break;
					}
				}
			}
		}

		// Move active player bullets upward & check collision with enemy
		for (int i = 0; i < MAXIUMUM_BULLETS; i++)
		{
			if (bullets[i].activated)
			{
				bullets[i].y -= bulletSpeed * dt;

				if (bullets[i].y < -bullet.height)
				{
					bullets[i].activated = false;
				}

				if (enemy.activated)
				{
					Rectangle bulletRec = { bullets[i].x, bullets[i].y, (float)bullet.width, (float)bullet.height };
					Rectangle enemyRec = { enemy.x, enemy.y, (float)currentEnemyTex.width, (float)currentEnemyTex.height };

					if (CheckCollisionRecs(bulletRec, enemyRec))
					{
						bullets[i].activated = false;
						enemy.y = -currentEnemyTex.height;
						enemyWaveTime = (float)GetRandomValue(0, 628) / 100.0f; // Random start position on wave
						enemyBankTimer = 0.0f;
						currentEnemyTex = enemyMid;
					}
				}
			}
		}

		// Move active enemy bullets downward & check collision with player
		Rectangle playerRec = { playerX, playerY, (float)ship.width, (float)ship.height };
		for (int i = 0; i < MAXIMIUM_ENEMY_BULLETS; i++)
		{
			if (enemyBullets[i].activated)
			{
				enemyBullets[i].y += enemyBulletSpeed * dt;

				if (enemyBullets[i].y > screenHeight)
				{
					enemyBullets[i].activated = false;
				}

				Rectangle eBulletRec = { enemyBullets[i].x, enemyBullets[i].y, (float)enemyBulletTex.width, (float)enemyBulletTex.height };
				if (CheckCollisionRecs(eBulletRec, playerRec) && playerHP > 0)
				{
					enemyBullets[i].activated = false;
					playerHP -= 20.0f;
					if (playerHP < 0.0f) playerHP = 0.0f;
				}
			}
		}

		BeginDrawing();
		ClearBackground(BLACK);

		DrawTexture(background, 0, 0, WHITE);

		if (enemy.activated)
		{
			DrawTexture(currentEnemyTex, (int)enemy.x, (int)enemy.y, WHITE);
		}

		// Draw active player bullets
		for (int i = 0; i < MAXIUMUM_BULLETS; i++)
		{
			if (bullets[i].activated)
			{
				DrawTexture(bullet, (int)bullets[i].x, (int)bullets[i].y, WHITE);
			}
		}

		// Draw active enemy bullets rotated 180 degrees so the rounded head faces downward
		for (int i = 0; i < MAXIMIUM_ENEMY_BULLETS; i++)
		{
			if (enemyBullets[i].activated)
			{
				DrawTextureEx(enemyBulletTex, { enemyBullets[i].x + enemyBulletTex.width, enemyBullets[i].y + enemyBulletTex.height }, 180.0f, 1.0f, WHITE);
			}
		}

		// Only draw player ship while HP is above 0
		if (playerHP > 0)
		{
			DrawTexture(ship, (int)playerX, (int)playerY, WHITE);
		}

		// Draw health bar UI
		DrawRectangle(15, 15, 150, 16, DARKGRAY);
		DrawRectangle(15, 15, (int)(150 * (playerHP / MaxHP)), 16, (playerHP > 30.0f) ? GREEN : RED);
		DrawRectangleLines(15, 15, 150, 16, WHITE);

		EndDrawing();
	}

	UnloadTexture(bullet);
	UnloadTexture(enemyBulletTex);
	UnloadTexture(background);
	UnloadTexture(player);
	UnloadTexture(playermovefullyleft);
	UnloadTexture(playermoveslightlyleft);
	UnloadTexture(playermoverightslightly);
	UnloadTexture(playermoverightfully);
	UnloadTexture(enemyMid);
	UnloadTexture(enemySlightlyLeft);
	UnloadTexture(enemyFullyLeft);
	UnloadTexture(enemySlightlyRight);
	UnloadTexture(enemyFullyRight);
	CloseWindow();

	return 0;
}