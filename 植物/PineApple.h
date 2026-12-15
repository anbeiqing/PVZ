#pragma once
#include"BasePlant.h"
#include"BaseZombie.h"

//菠萝吹雪
class PineApple :public BasePlant
{
	enum class PineAppleState
	{
		Idle, Attack
	}state = PineAppleState::Idle;
	Timer attackTimerHandle;
	BoxCollider* box1;

	float damage = 15;

	Animation idle;
	Animation attack;

	std::unordered_set<Object*>overlapZombies;
	BaseZombie* attackTarget = nullptr;
public:
	PineApple();
	virtual void Activate() override;
	virtual void BeginPlay()override;
	void Update()override;

	virtual void OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
	virtual void EndOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
};