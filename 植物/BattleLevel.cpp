#include "BattleLevel.h"
#include"GameStatic.h"
#include"SpriteRenderer.h"
#include"Sprite.h"
#include"sun.h"

#include"Math.h"
#include"PeaShooter.h"
#include"SunFlower.h"
#include"Zombie.h"
#include"BattleController.h"
#include"naiwa.h"
#include"LawnGrid.h"
#include"Bucketzombie.h"
#include"Hatzombie.h"

BattleLevel::BattleLevel()
{
	bg0 = GameStatics::CreateObject<StaticMesh>(Vector2D(0, 0));
	bg0->GetComponentByClass<SpriteRenderer>()->LoadSprite("bg0");


	
	//CreateObject 内部是先 BeginPlay 再 SetLocalPosition，位置相关的行号必须在创建返回后再初始化
	if (HatZombie* zombie = GameStatics::CreateObject<HatZombie>(Vector2D(500, 175)))zombie->InitRow();
	if (Naiwa* naiwa = GameStatics::CreateObject<Naiwa>(Vector2D(500, 125)))naiwa->InitRow();
	
}

void BattleLevel::Update()
{
	;
}

void BattleLevel::Render()
{
	//左上角的阳光计数板
	int sunshine = 0;
	if (BattleController* pController = Cast<BattleController>(GameStatics::GetController()))
		sunshine = pController->GetSunshineNum();

	setfillcolor(RGB(255, 247, 213));
	//solidrectangle(10, 24, 130, 56);
	setlinecolor(RGB(120, 90, 40));
	//rectangle(10, 24, 130, 56);

	setbkmode(TRANSPARENT);
	settextcolor(RGB(90, 60, 20));
	settextstyle(20, 0, "微软雅黑");
	//outtextxy(22, 28, (std::string("阳光:") + std::to_string(sunshine)).c_str());
}

void BattleLevel::BeginPlay()
{
	LawnGrid::Get().Clear();//进入新战斗前清空占位表
	//控制器会顺带创建相机并登记 mainWorld.mainCamera
	GameStatics::CreateController<BattleController>();
}
