#pragma once
#include "ConsoleObject.h"

class Player : public ConsoleObject
{
	using Super = ConsoleObject;

public:
	Player();
	~Player();

public:
	virtual void Move(int deltaX, int deltaY) override;
	virtual void Update() override;
	virtual void Render() override;
	virtual void Clear() override;
};

