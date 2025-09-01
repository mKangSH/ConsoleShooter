#include "pch.h"
#include "Projectile.h"
#include "ConsoleUtility.h"

Projectile::Projectile(int startX, int startY) : Super(startX, startY)
{
}

Projectile::~Projectile()
{
}

void Projectile::Move(int deltaX, int deltaY)
{
	Super::Move(deltaX, deltaY);
}

void Projectile::Render()
{
	const char* projectileModel =
		"_^_ \n"
		" | \n"
		"_|_\n";

	ConsoleUtility::PrintAt(X, Y, projectileModel);
}

void Projectile::Clear()
{
	const char* emptyModel =
		"    \n"
		"    \n"
		"    \n";
	ConsoleUtility::PrintAt(X, Y, emptyModel);
}