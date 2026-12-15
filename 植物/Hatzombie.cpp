#include "Hatzombie.h"

HatZombie::HatZombie()
{
	renderer->SetLayer(2);
	walk.Load("hatwalk");
	walk.SetInterval(0.04f);
	ani->Insert("walk", walk);
	ani->SetNode("walk");


	eat.Load("hateat");
	eat.SetInterval(0.06f);
	ani->Insert("eat", eat);
	blood = 430;
}
void HatZombie::Update()
{
	BaseZombie::Update();
	if (blood > 0 && blood <= 200) {
		walk.Load("normalwalk");
		eat.Load("normaleat");

	}
	
}

