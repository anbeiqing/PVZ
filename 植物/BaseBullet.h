#pragma once
#include"Sprite.h"
class BaseBullet :public Sprite
{
protected:
	SpriteRenderer* renderer;
	class CircleCollider* circle;

	int damage = 20;
public:
	BaseBullet();
	virtual void BeginPlay();

	virtual void OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
};
