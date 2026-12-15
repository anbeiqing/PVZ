#pragma once
#include"BasePlant.h"

//双发豌豆射手
class Doubleshooter :public BasePlant
{
	AnimationDelegate shootEvent;
	Animation idle;
public:
	Doubleshooter();
	virtual void BeginPlay()override;


	void Shoot();
};
