#include "pch.h"
#include "Enemy.h"
#include "ConsoleUtility.h"

Enemy::Enemy(int startX, int startY) : Super(startX, startY)
{
}

Enemy::~Enemy()
{
}

void Enemy::Move(int deltaX, int deltaY)
{
	Super::Move(deltaX, deltaY);
}

void Enemy::Render()
{
	const char* enemyModel =
		"  ___  \n"
		" / _ \\ \n"
		"| (_) |\n"
		" \\___/ \n";

	ConsoleUtility::PrintAt(X, Y, enemyModel);
}

void Enemy::Clear()
{
}
