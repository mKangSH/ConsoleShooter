#pragma once
#include "ConsoleObject.h"

enum class ProjectileOwnerType
{
	Player,
	Enemy
};

class Projectile : public ConsoleObject
{
	using Super = ConsoleObject;

public:
	Projectile(int startX, int startY, ProjectileOwnerType ownerType);
	~Projectile();

public:
	virtual void Move(int deltaX, int deltaY) override;
	virtual void Render() override;
	virtual void Clear() override;

public:
	bool CheckCollision(const ConsoleObject& object) const;
	
public:
	ProjectileOwnerType GetOwnerType() const { return OwnerType; }

private:
	ProjectileOwnerType OwnerType;
};

