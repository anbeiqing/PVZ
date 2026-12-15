#pragma once
#include"BasePlant.h"
class Mine :public BasePlant
{
	Animation idle;
	AnimationDelegate dieEvent;
	Animation boom;
	int damage = 600;
public:
	Mine();
	virtual void BeginPlay()override;
	void Update()override;
	virtual void Activate() override;
	virtual void OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
	
	
};