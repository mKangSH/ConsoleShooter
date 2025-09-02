#include "pch.h"
#include "Enemy.h"
#include "ConsoleUtility.h"

Enemy::Enemy(int startX, int startY) : Super(startX, startY)
{
	XSpeed = 1;
	YSpeed = 0;
}

Enemy::~Enemy()
{
}

void Enemy::Move(int deltaX, int deltaY)
{
	Super::Move(XSpeed, YSpeed);
}

void Enemy::Update()
{
}

void Enemy::Render()
{
	const char* enemyModel =
		" _____ \n"
		"|  _  |\n"
		"| (+) |\n"
		"|_| |_|\n"
		"  | |  \n";

	BoundingWidth = 7;
	BoundingHeight = 5;

	ConsoleUtility::PrintAt(X, Y, enemyModel);
}

void Enemy::Clear()
{
	const char* emptyModel =
		"       \n"
		"       \n"
		"       \n"
		"       \n";

	BoundingWidth = 0;
	BoundingHeight = 0;

	ConsoleUtility::PrintAt(X, Y, emptyModel);
}
