#include "naiwa.h"

Naiwa::Naiwa()
{
	renderer->SetLayer(2);
	walk.Load("naiwa");
	walk.SetInterval(0.04f);
	ani->Insert("walk", walk);
	ani->SetNode("walk");


	eat.Load("naieat");
	eat.SetInterval(0.06f);
	ani->Insert("eat", eat);
}

void Naiwa::Update()
{
	BaseZombie::Update();
}
