#include "mine.h"
#include"BaseZombie.h"
#include"Collider.h"
#include"Delegate.h"
#include"LawnGrid.h"

Mine::Mine()
{
	idle.Load("mine");
	ani->Insert("idle", idle);
	idle.SetInterval(0.1f);
	boom.Load("boom");
	boom.SetInterval(1.1f);
	ani->Insert("boom", boom);//必须注册进动画池，否则 SetNode("boom") 会解引用 animations.end()（未定义行为）
	ani->SetNode("idle");
	dieEvent.Bind([this]() {Destory();});
	boom.AddNotification(0, dieEvent);
	box->SetType(CollisionType::Bullet);
}

void Mine::BeginPlay()
{
	Sprite::BeginPlay();
	//添加碰撞事件
	box->OnComponentBeginOverlap.AddDynamic(this, &Mine::OnOverlap);
}

void Mine::Update()
{
	BasePlant::Update();
}

void Mine::Activate()
{
	BasePlant::Activate();
	box->Activate();
}

void Mine::OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor)
{
	if (blood <= 0)return;//已经引爆过（爆炸动画播放中），不再重复触发
	BaseZombie* ABaseZombie = Cast<BaseZombie>(otherActor);
	if (!ABaseZombie)return;

	blood = 0;//标记已引爆：铲除/受伤不再生效，也阻止重复触发
	LawnGrid::Get().Release(this);
	box->Deactivate();//停止碰撞，爆炸期间不再触发其它僵尸
	ABaseZombie->GetDamage(damage);

	ani->SetNode("boom");
}

