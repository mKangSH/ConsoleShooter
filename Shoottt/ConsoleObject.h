#pragma once

class ConsoleObject
{
public:
	ConsoleObject(int startX = 0, int startY = 0) : X(startX), Y(startY) { }
	virtual ~ConsoleObject() { }

public:
	virtual void Move(int deltaX, int deltaY) { X += deltaX; Y += deltaY; }
	virtual void Update() {}
	virtual void Render() {}
	virtual void Clear() {}

public:
	int GetX() const { return X; }
	int GetY() const { return Y; }
	
	int GetBoundingWidth() const { return BoundingWidth; }
	int GetBoundingHeight() const { return BoundingHeight; }

	int GetXSpeed() const { return XSpeed; }
	int GetYSpeed() const { return YSpeed; }

public:
	void SetXSpeed(int speed) { XSpeed = speed; }
	void SetYSpeed(int speed) { YSpeed = speed; }

protected:
	int X;
	int Y;

	int BoundingWidth = 0;
	int BoundingHeight = 0;

	int XSpeed = 0;
	int YSpeed = 0;
};

