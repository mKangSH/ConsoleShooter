#include "pch.h"
#include "ConsoleUtility.h"
#include "Player.h"
#include <vector>
#include <random>
#include "Projectile.h"
#include "Enemy.h"
#include "ConsoleBigChar.h"

void Initialize();
void EnterLobby();
void Cleanup();

void RenderLobby(int selectedMenu);
void RenderOptions();
void StartGame();

int main()
{
	Initialize();

	EnterLobby();

	Cleanup();
}

void Initialize()
{
	ConsoleUtility::Initialize();
}

void EnterLobby()
{
	int selectedMenu = 0;

	while (true)
	{
		if (GetKeyState(VK_ESCAPE) & 0x8000)
		{
			break;
		}

		if (GetAsyncKeyState(VK_UP) & 0x0001)
		{
			selectedMenu = (selectedMenu - 1 + 3) % 3;
		}
		else if (GetAsyncKeyState(VK_DOWN) & 0x0001)
		{
			selectedMenu = (selectedMenu + 1) % 3;
		}

		if (GetAsyncKeyState(VK_RETURN) & 0x0001)
		{
			if (selectedMenu == 0) // Start Game
			{
				StartGame();
			}
			else if (selectedMenu == 1) // Options
			{
				RenderOptions();
			}
			else if (selectedMenu == 2) // Exit
			{
				break;
			}
		}

		ConsoleUtility::UpdateScreenBufferInfo();

		RenderLobby(selectedMenu);

		ConsoleUtility::Present();
	}

	ConsoleUtility::Present();
}

void Cleanup()
{
	ConsoleUtility::Cleanup();
}

void RenderLobby(int selectedMenu)
{
	// Shoottt
	using namespace ConsoleBigChar;
	const char* bigCharArray[] = {
		BigChar_S,
		BigChar_H,
		BigChar_O,
		BigChar_O,
		BigChar_T,
		BigChar_T,
		BigChar_T
	};

	int xPos = BigChar_Width * 0 + 5;
	for (const char* bigChar : bigCharArray)
	{
		ConsoleUtility::PrintAt(xPos, 15, bigChar);
		xPos += BigChar_Width + 2;
	}

	ConsoleUtility::SetTextColor(CC_DARKGRAY, CC_CYAN);

	const char* menu =
		"1. Start Game\n\n"
		"2. Options\n\n"
		"3. Exit\n\n";

	const char* selector = "->";
	switch (selectedMenu)
	{
		case 0:
		{
			ConsoleUtility::PrintAt(35, 30, selector);
		}
		break;

		case 1:
		{
			ConsoleUtility::PrintAt(35, 32, selector);
		}
		break;

		case 2:
		{
			ConsoleUtility::PrintAt(35, 34, selector);
		}
		break;
	}

	ConsoleUtility::PrintAt(40, 30, menu);
	ConsoleUtility::PrintVerticalSeperator(100);
}

void RenderOptions()
{
	using namespace ConsoleBigChar;
	ConsoleUtility::SetTextColor(CC_DARKGRAY, CC_CYAN);

	const char* bigCharArray[] = {
		BigChar_O,
		BigChar_P,
		BigChar_T,
		BigChar_I,
		BigChar_O,
		BigChar_N
	};

	int xPos = BigChar_Width * 0 + 5;
	for (const char* bigChar : bigCharArray)
	{
		ConsoleUtility::PrintAt(xPos, 15, bigChar);
		xPos += BigChar_Width + 5;
	}

	const char* options =
		"Options are not available yet.\n\n"
		"Press ESC to return to the main menu.\n";

	ConsoleUtility::PrintAt(30, 30, options);
	ConsoleUtility::PrintVerticalSeperator(100);
	ConsoleUtility::Present();

	while (true)
	{
		if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
		{
			break;
		}
	}
}

void StartGame()
{
	Player player;

	std::vector<Enemy> enemies;
	Enemy enemy1(20, 5);
	Enemy enemy2(40, 10);
	Enemy enemy3(10, 2);
	enemies.push_back(enemy1);
	enemies.push_back(enemy2);
	enemies.push_back(enemy3);

	std::vector<Projectile> Projectiles;

	ConsoleUtility::SetTextColor(CC_BLACK, CC_YELLOW);

	LARGE_INTEGER frequency;
	LARGE_INTEGER startTime;
	LARGE_INTEGER enemyShootTimer;
	LARGE_INTEGER enemyCreateTimer;

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&startTime);
	QueryPerformanceCounter(&enemyShootTimer);
	QueryPerformanceCounter(&enemyCreateTimer);

	std::default_random_engine generator;
	std::uniform_int_distribution<int> distribution(0, 99);

	while(true)
	{
		if (GetKeyState(VK_ESCAPE) & 0x8000)
		{
			break;
		}

		ConsoleUtility::UpdateScreenBufferInfo();
		ConsoleUtility::SetTextColor(CC_DARKGRAY, CC_CYAN);

		LARGE_INTEGER currentTime;
		QueryPerformanceCounter(&currentTime);

		double playerShootElapsedTime = static_cast<double>(currentTime.QuadPart - startTime.QuadPart) / frequency.QuadPart;
		if (GetAsyncKeyState(VK_SPACE) & 0x8000 && playerShootElapsedTime >= 0.5)
		{
			QueryPerformanceCounter(&startTime);
			Projectiles.push_back(Projectile(player.GetX() + 3, player.GetY() - 3, ProjectileOwnerType::Player));
		}

		double enemyCreateElapsedTime = static_cast<double>(currentTime.QuadPart - enemyCreateTimer.QuadPart) / frequency.QuadPart;
		// 5초마다 새로운 적 생성
		if (enemyCreateElapsedTime >= 2.5)
		{
			QueryPerformanceCounter(&enemyCreateTimer);
			int enemyX = distribution(generator) % (ConsoleUtility::GetMapWidth() - 10);
			int enemyY = distribution(generator) % (ConsoleUtility::GetMapHeight() / 2);
			enemies.push_back(Enemy(enemyX, enemyY));
		}

		// 적의 총알 발사 쿨타임
		bool isEnemyShoot = false;
		double enemyShootElapsedTime = static_cast<double>(currentTime.QuadPart - enemyShootTimer.QuadPart) / frequency.QuadPart;
		if (enemyShootElapsedTime >= 0.4)
		{
			// 70% 확률로 적이 총알 발사
			QueryPerformanceCounter(&enemyShootTimer);
			isEnemyShoot = (distribution(generator) < 70);
		}

		for (Enemy& enemy : enemies)
		{
			// Move
			if (ConsoleUtility::CanMoveTo(enemy.GetX() + enemy.GetXSpeed(), enemy.GetY() + enemy.GetYSpeed(), enemy.GetBoundingWidth(), enemy.GetBoundingHeight()))
			{
				enemy.Move(0, 0);
			}
			else
			{
				enemy.SetXSpeed(-enemy.GetXSpeed());
				enemy.Move(0, 0);
			}

			if (isEnemyShoot)
			{
				Projectiles.push_back(Projectile(enemy.GetX() + 3, enemy.GetY() + 5, ProjectileOwnerType::Enemy));
			}
		}
		
		// 동시 입력이 가능하도록 if 문을 각각 처리
		if (GetAsyncKeyState(VK_LEFT) & 0x8000)
		{
			if (ConsoleUtility::CanMoveTo(player.GetX() - 1, player.GetY(), player.GetBoundingWidth(), player.GetBoundingHeight()))
			{
				player.Move(-1, 0);
			}
		}
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
		{
			if (ConsoleUtility::CanMoveTo(player.GetX() + 1, player.GetY(), player.GetBoundingWidth(), player.GetBoundingHeight()))
			{
				player.Move(1, 0);
			}
		}
		if (GetAsyncKeyState(VK_UP) & 0x8000)
		{
			if (ConsoleUtility::CanMoveTo(player.GetX(), player.GetY() - 1, player.GetBoundingWidth(), player.GetBoundingHeight()))
			{
				player.Move(0, -1);
			}
		}
		if (GetAsyncKeyState(VK_DOWN) & 0x8000)
		{
			if (ConsoleUtility::CanMoveTo(player.GetX(), player.GetY() + 1, player.GetBoundingWidth(), player.GetBoundingHeight()))
			{
				player.Move(0, 1);
			}
		}

		for (Projectile& projectile : Projectiles)
		{
			projectile.Move(0, 2);

			// 화면 밖으로 나가면 제거
			if (projectile.GetY() < 0 || projectile.GetY() >= ConsoleUtility::GetMapHeight())
			{
				projectile = Projectiles.back();
				Projectiles.pop_back();
				continue;
			}

			if (projectile.GetOwnerType() == ProjectileOwnerType::Player)
			{
				for (Enemy& enemy : enemies)
				{
					// 플레이어의 총알이 적과 충돌했는지 확인
					if (projectile.CheckCollision(enemy))
					{
						// 충돌한 적 제거
						enemy = enemies.back();
						enemies.pop_back();

						// 충돌한 총알 제거
						projectile = Projectiles.back();
						Projectiles.pop_back();
					}
				}
			}
			else
			{
				// 적의 총알이 플레이어와 충돌했는지 확인
				if (projectile.CheckCollision(player))
				{
					// 게임 오버 처리 (여기서는 단순히 종료)
					return;
				}
			}
		}

		player.Render();
		
		for (Enemy& enemy : enemies)
		{
			enemy.Render();
		}

		for (Projectile& projectile : Projectiles)
		{
			projectile.Render();
		}

		ConsoleUtility::PrintVerticalSeperator(100);
		ConsoleUtility::Present();
	}
}