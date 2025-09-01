#pragma once

class ConsoleObject
{
public:
	ConsoleObject(int startX = 0, int startY = 0) : X(startX), Y(startY)
	{
	}

	virtual ~ConsoleObject() {}

public:
	virtual void Move(int deltaX, int deltaY) { X += deltaX; Y += deltaY; }
	virtual void Render() {}
	virtual void Clear() {}

public:
	int GetX() const { return X; }
	int GetY() const { return Y; }

protected:
	int X;
	int Y;
};

