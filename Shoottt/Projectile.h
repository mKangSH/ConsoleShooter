#pragma once
#include "ConsoleObject.h"

class Projectile : public ConsoleObject
{
	using Super = ConsoleObject;

public:
	Projectile(int startX, int startY);
	~Projectile();

public:
	virtual void Move(int deltaX, int deltaY) override;
	virtual void Render() override;
	virtual void Clear() override;
};

