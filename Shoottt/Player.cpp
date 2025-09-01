#include "pch.h"
#include "Player.h"
#include "ConsoleUtility.h"

Player::Player() : Super(10, 10)
{
}

Player::~Player()
{

}

void Player::Move(int deltaX, int deltaY)
{
	Super::Move(deltaX, deltaY);
}

void Player::Render()
{
	const char* playerModel =
		"    _    \n"
		" __| |__ \n"
		"|       |\n"
		"|       |\n"
		"|       |\n"
		"|_______|\n";

	ConsoleUtility::PrintAt(X, Y, playerModel);
}

void Player::Clear()
{
}
