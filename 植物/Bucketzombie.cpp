#include "Bucketzombie.h"

BucketZombie::BucketZombie()
{
	renderer->SetLayer(2);
	walk.Load("bucketwalk");
	walk.SetInterval(0.04f);
	ani->Insert("walk", walk);
	ani->SetNode("walk");


	eat.Load("bucketeat");
	eat.SetInterval(0.06f);
	ani->Insert("eat", eat);
	blood = 690;
}
void BucketZombie::Update()
{
	BaseZombie::Update();
	if (blood > 0 && blood <= 200) {
		walk.Load("normalwalk");
		eat.Load("normaleat");

	}

}
