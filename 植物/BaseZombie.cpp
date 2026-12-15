#include "BaseZombie.h"
#include"LawnGrid.h"
#include"GameStatic.h"
#include"BattleController.h"


BaseZombie::BaseZombie()
{
	renderer = GetComponentByClass<SpriteRenderer>();
	renderer->SetLayer(2);
	box = ConstructComponent<BoxCollider>();
	box->SetAttachTo(root);
	box->SetSize({ 40,80 });
	box->SetType(CollisionType::Zombie);//设置类型
	box->AddPosition(15, 40);
	ani = ConstructComponent<Animator>();


	die.Load("normaldeath");
	die.SetInterval(0.16f);
	ani->Insert("die", die);
	

	dieEvent.Bind([this]() {Destory();});
	die.AddNotification(0, dieEvent);//0是从最后一帧切换到第0帧时
}

void BaseZombie::BeginPlay()
{
	Sprite::BeginPlay();
	//添加碰撞事件
	box->OnComponentBeginOverlap.AddDynamic(this, &BaseZombie::OnOverlap);
	box->OnComponentEndOverlap.AddDynamic(this, &BaseZombie::EndOverlap);

	eatTimerHandle.Bind(0.5f, [this]() {if (eatingPlant && blood > 0)eatingPlant->GetDamage(damage);},true);
	eatTimerHandle.Stop();
}

void BaseZombie::Update()
{
	Sprite::Update();
	if (blood > 0 && state == ZombieState::Walk)AddLocalPosition({ -speed,0 });
}

void BaseZombie::GetDamage(float dmg)
{
	if (blood <= 0)return;//已进入死亡流程，忽略后续伤害
	blood -= dmg;
	Blink();//受击闪烁
	if (blood <= 0) {
		//死亡：停止啃食，切死亡动画（动画播完由 die 通知 Destory）
		eatTimerHandle.Stop();
		eatingPlant = nullptr;
		state = ZombieState::Standing;
		ani->SetNode("die");
		//击杀计数：通知战斗控制器（累计 20 个即胜利）
		if (BattleController* pController = Cast<BattleController>(GameStatics::GetController()))
			pController->OnZombieKilled();
	}
}

void BaseZombie::OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor)
{
	if (otherComp->GetType() != CollisionType::Plant)return;
	if (blood <= 0)return;//死亡过程中不再啃食
	if (otherActor == nullptr)return;

	//按行：只啃同一行的植物（植物已种下时 cellRow 有效）
	BasePlant* plant = Cast<BasePlant>(otherActor);
	if (plant && lane >= 0 && plant->GetCellRow() >= 0 && plant->GetCellRow() != lane)return;

	overlapPlants.insert(otherActor);

	if (state == ZombieState::Walk)
	{
		state = ZombieState::Standing;
		ani->SetNode("eat");
		eatingPlant = Cast<BasePlant>(otherActor);
		eatTimerHandle.Continue();
	}
	
}

void BaseZombie::EndOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor)
{
	if (otherComp->GetType() != CollisionType::Plant)return;
	if (blood <= 0)return;//死亡过程中不切回行走动画

	overlapPlants.erase(otherActor);

	if (overlapPlants.empty())
	{
		state = ZombieState::Walk;
		ani->SetNode("walk");
		eatingPlant = nullptr;
		eatTimerHandle.Stop();
	}
	else
	{
		eatingPlant = Cast<BasePlant>(*overlapPlants.begin());
	}	
}

void BaseZombie::InitRow()
{
	//碰撞盒中心（对象坐标）：盒中心图素 y = 2*objY + box本地y + box高/2
	float centerY = GetLocalPosition().y + (box->GetLocalPosition().y + box->GetSize().y * 0.5f) * 0.5f;
	int row = LawnGrid::RowOfWorldY(centerY);
	if (row >= 0)SetLane(row);
}

void BaseZombie::SetLane(int row)
{
	if (row < 0 || row >= LawnGrid::RowCount)return;
	lane = row;
	//把碰撞盒中心对齐到该行中线：盒中心图素 y = 2*objY + centerOffset
	float centerOffset = box->GetLocalPosition().y + box->GetSize().y * 0.5f;
	float rowCenterPx = LawnGrid::LawnPy + (row + 0.5f) * LawnGrid::CellPxH;
	SetLocalPosition(Vector2D(GetLocalPosition().x, (rowCenterPx - centerOffset) * 0.5f));
}

bool BaseZombie::HasZombieInRow(int row, float rightOfX)
{
	for (BaseZombie* zombie : GameStatics::FindObjectsOfClass<BaseZombie>()) {
		if (!zombie || !zombie->IsAlive())continue;
		if (zombie->lane != row)continue;
		if (zombie->blood <= 0)continue;//正在播死亡动画的僵尸不再算目标
		if (zombie->GetWorldPosition().x <= rightOfX)continue;
		return true;
	}
	return false;
}
