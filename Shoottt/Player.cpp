#include "pch.h"
#include "Player.h"
#include "ConsoleUtility.h"

Player::Player() : Super(45, 50)
{
	XSpeed = 2;
	YSpeed = 1;
}

Player::~Player()
{

}

void Player::Move(int deltaX, int deltaY)
{
	Super::Move(deltaX * XSpeed, deltaY * YSpeed);
}

// 플레이어 입력 처리 (화살표 키)
void Player::Update()
{
	
}

void Player::Render()
{
	// TODO : Mesh 처리
	const char* playerModel =
		"__     __\n"
		"| __^__ |\n"
		"|  +|+  |\n"
		"| __|__ |\n"
		"|  + +  |\n"
		"|_______|\n";

	BoundingWidth = 9;
	BoundingHeight = 6;

	ConsoleUtility::PrintAt(X, Y, playerModel);
}

void Player::Clear()
{
	const char* emptyModel =
		"         \n"
		"         \n"
		"         \n"
		"         \n"
		"         \n"
		"         \n";

	BoundingWidth = 0;
	BoundingHeight = 0;

	ConsoleUtility::PrintAt(X, Y, emptyModel);
}
