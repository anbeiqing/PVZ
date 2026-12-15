#include "Doubleshooter.h"

#include"GameStatic.h"
#include"Pea.h"
#include"BaseZombie.h"

Doubleshooter::Doubleshooter()
{

	idle.Load("doubleshooter");
	idle.SetInterval(0.06f);
	ani->Insert("idle", idle);
	ani->SetNode("idle");

	shootEvent.Bind(this, &Doubleshooter::Shoot);
	idle.AddNotification(11, shootEvent);
	idle.AddNotification(13, shootEvent);
}

void Doubleshooter::BeginPlay()
{
	;
}

void Doubleshooter::Shoot()
{
	if (!IsPlanted() || blood <= 0)return;//拖拽预览中的种子、已死亡的射手都不开火
	if (cellRow < 0)return;
	//按行射击：只有同一行、且在射手右侧还有活着的僵尸时才发射
	if (!BaseZombie::HasZombieInRow(cellRow, GetWorldPosition().x))return;
	GameStatics::CreateObject<Pea>(GetWorldPosition() + Vector2D(15, 5));
}
