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


	
	//本局的僵尸全部由 BattleController 的出场表在 15 秒后开始定时生成（共 20 只），
	//这里不再预先放置僵尸
	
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
