#include "pch.h"
#include "ConsoleUtility.h"
#include "Player.h"
#include <vector>
#include <random>
#include "Projectile.h"
#include "Enemy.h"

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
		if (GetAsyncKeyState(VK_ESCAPE) & 0x0001)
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

}

void RenderLobby(int selectedMenu)
{
	// Shoottt
	const char* title =
		"  _____ _                       _        _        _      \n"
		" / ____| |                     | |      | |      | |     \n"
		"| (___ | |___  _____  _____  __| |__  __| |__  __| |__   \n"
		" \\___  | __  ||  _  ||  _  ||__   __||__   __||__   __| \n"
		" ____) | | | || |_| || |_| |   | |__    | |__    | |__   \n"
		"|_____/|_| |_||_____||_____|   |____|   |____|   |____|  \n"
		"                                                         \n"
		"                                                         \n";

	ConsoleUtility::SetTextColor(CC_DARKGRAY, CC_CYAN);
	ConsoleUtility::PrintAt(20, 15, title);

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

	std::vector<Projectile> projectiles;

	ConsoleUtility::SetTextColor(CC_BLACK, CC_YELLOW);

	LARGE_INTEGER frequency;
	LARGE_INTEGER startTime;
	LARGE_INTEGER endTime;

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&startTime);

	std::default_random_engine generator;
	std::uniform_int_distribution<int> distribution(0, 99);

	while(true)
	{
		if (GetAsyncKeyState(VK_ESCAPE) & 0x0001)
		{
			break;
		}

		ConsoleUtility::UpdateScreenBufferInfo();
		ConsoleUtility::SetTextColor(CC_DARKGRAY, CC_CYAN);

		for (Enemy& enemy : enemies)
		{
			bool isEnemyExistLeftOfPlayer = (enemy.GetX() < player.GetX());
			int probabilityOfMovingTowardsPlayer = isEnemyExistLeftOfPlayer ? 70 : 30;

			if (distribution(generator) < probabilityOfMovingTowardsPlayer)
			{
				enemy.Move(-1, 0);
			}
			else
			{
				enemy.Move(1, 0);
			}
		}
		
		if (GetAsyncKeyState(VK_LEFT) & 0x8000)
		{
			player.Move(-1, 0);
		}
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
		{
			player.Move(1, 0);
		}
		if (GetAsyncKeyState(VK_UP) & 0x8000)
		{
			player.Move(0, -1);
		}
		if (GetAsyncKeyState(VK_DOWN) & 0x8000)
		{
			player.Move(0, 1);
		}

		QueryPerformanceCounter(&endTime);
		double elapsedTime = static_cast<double>(endTime.QuadPart - startTime.QuadPart) / frequency.QuadPart;
		// 스페이스바를 누르면 총알 발사 쿨타임이 필요함
		if (GetAsyncKeyState(VK_SPACE) & 0x8000 && elapsedTime >= 1.0)
		{
			QueryPerformanceCounter(&startTime);

			projectiles.push_back(Projectile(player.GetX() + 3, player.GetY() - 3));
		}

		player.Render();

		for (Projectile& projectile : projectiles)
		{
			projectile.Move(0, -1);
			
			// 화면 밖으로 나가면 제거
			if (projectile.GetY() < 0)
			{
				projectile = projectiles.back();
				projectiles.pop_back();
			}
		}

		for (Enemy& enemy : enemies)
		{
			for (Projectile& projectile : projectiles)
			{
				// 총알이 적과 충돌했는지 확인
				if (projectile.GetX() >= enemy.GetX() && projectile.GetX() <= enemy.GetX() + 6 &&
					projectile.GetY() >= enemy.GetY() && projectile.GetY() <= enemy.GetY() + 3)
				{
					// 충돌한 적 제거
					enemy = enemies.back();
					enemies.pop_back();

					// 충돌한 총알 제거
					projectile = projectiles.back();
					projectiles.pop_back();
				}
			}
		}

		for (Enemy& enemy : enemies)
		{
			enemy.Render();
		}

		for (Projectile& projectile : projectiles)
		{
			projectile.Render();
		}

		ConsoleUtility::PrintVerticalSeperator(100);

		ConsoleUtility::Present();
	}
}