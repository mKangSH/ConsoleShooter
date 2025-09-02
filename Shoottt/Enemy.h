#pragma once
#include "ConsoleObject.h"

class Enemy : public ConsoleObject
{
	using Super = ConsoleObject;

public:
	Enemy(int startX, int startY);
	~Enemy();

public:
	virtual void Move(int deltaX, int deltaY) override;
	virtual void Update() override;
	virtual void Render() override;
	virtual void Clear() override;
};

