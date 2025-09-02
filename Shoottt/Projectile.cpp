#include "pch.h"
#include "Projectile.h"
#include "ConsoleUtility.h"

Projectile::Projectile(int startX, int startY, ProjectileOwnerType ownerType) : Super(startX, startY)
{
	OwnerType = ownerType;

	if (OwnerType == ProjectileOwnerType::Player)
	{
		XSpeed = 0;
		YSpeed = -1; // 플레이어의 총알은 위로 이동
	}
	else
	{
		XSpeed = 0;
		YSpeed = 1;  // 적의 총알은 아래로 이동
	}
}

Projectile::~Projectile()
{
}

void Projectile::Move(int deltaX, int deltaY)
{
	Super::Move(deltaX * XSpeed, deltaY * YSpeed);
}

void Projectile::Render()
{
	const char* projectileModel;
	if (OwnerType == ProjectileOwnerType::Player)
	{
		projectileModel =
			"_^_\n"
			" | \n"
			"_|_\n";
	}
	else
	{
		projectileModel =
			" _ \n"
			"| |\n"
			"|_|\n";
	}

	BoundingWidth = 3;
	BoundingHeight = 3;

	ConsoleUtility::PrintAt(X, Y, projectileModel);
}

void Projectile::Clear()
{
	const char* emptyModel =
		"   \n"
		"   \n"
		"   \n";

	BoundingWidth = 0;
	BoundingHeight = 0;

	ConsoleUtility::PrintAt(X, Y, emptyModel);
}

bool Projectile::CheckCollision(const ConsoleObject& object) const
{
	return (object.GetX() < X + BoundingWidth &&
		object.GetX() + object.GetBoundingWidth() > X &&
		object.GetY() < Y + BoundingHeight &&
		object.GetY() + object.GetBoundingHeight() > Y);
}
