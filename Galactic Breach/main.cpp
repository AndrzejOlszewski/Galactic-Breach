#include <raylib.h>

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
	Texture2D enemyTex = LoadTexture("Assets/enemy_1_r_m.png");
	Texture2D enemyBulletTex = LoadTexture("Assets/plasma_1.png");

	// Fixed: renamed enemyBullets speed variable to enemyBulletSpeed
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
		(screenWidth / 2.0f) - (enemyTex.width / 2.0f),
		40.0f,
		true
	};
	float enemySpeed = 80.0f;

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
		enemyFiretimer += dt; // Fixed: counts up the enemy's firing timer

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

		// Move enemy downward & spawn enemy bullets
		if (enemy.activated)
		{
			enemy.y += enemySpeed * dt;
			if (enemy.y > screenHeight)
			{
				enemy.y = -enemyTex.height;
				enemy.x = (float)GetRandomValue(0, screenWidth - enemyTex.width);
			}

			if (enemyFiretimer >= enemyFireRate && enemy.y > 0)
			{
				for (int i = 0; i < MAXIMIUM_ENEMY_BULLETS; i++)
				{
					if (!enemyBullets[i].activated)
					{
						enemyBullets[i].activated = true;
						enemyBullets[i].x = enemy.x + (enemyTex.width / 2.0f) - (enemyBulletTex.width / 2.0f);
						enemyBullets[i].y = enemy.y + enemyTex.height;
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
					Rectangle enemyRec = { enemy.x, enemy.y, (float)enemyTex.width, (float)enemyTex.height };

					if (CheckCollisionRecs(bulletRec, enemyRec))
					{
						bullets[i].activated = false;
						enemy.y = -enemyTex.height;
						enemy.x = (float)GetRandomValue(0, screenWidth - enemyTex.width);
					}
				}
			}
		}

		// Step 3: Move active enemy bullets downward & check collision with player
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
			DrawTexture(enemyTex, (int)enemy.x, (int)enemy.y, WHITE);
		}

		// Draw active player bullets
		for (int i = 0; i < MAXIUMUM_BULLETS; i++)
		{
			if (bullets[i].activated)
			{
				DrawTexture(bullet, (int)bullets[i].x, (int)bullets[i].y, WHITE);
			}
		}

		// Step 4: Draw active enemy bullets
		for (int i = 0; i < MAXIMIUM_ENEMY_BULLETS; i++)
		{
			if (enemyBullets[i].activated)
			{
				DrawTexture(enemyBulletTex, (int)enemyBullets[i].x, (int)enemyBullets[i].y, WHITE);
			}
		}

		// Only draw player ship while HP is above 0
		if (playerHP > 0)
		{
			DrawTexture(ship, (int)playerX, (int)playerY, WHITE);
		}

		// Step 5: Draw health bar UI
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
	UnloadTexture(enemyTex);
	CloseWindow();

	return 0;
}
