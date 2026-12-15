#include "PineApple.h"

PineApple::PineApple()
{
	idle.Load("pineapple");
	idle.SetInterval(0.06f);
	attack.Load("pineapple_attack");
	attack.SetInterval(0.1f);
	ani->Insert("idle", idle);
	ani->Insert("attack", attack);
	ani->SetNode("idle");
	box->AddLocalPosition({ 20,10 });

	box1 = ConstructComponent<BoxCollider>();
	box1->SetAttachTo(root);
	box1->SetSize({ 100,80 });
	box1->SetType(CollisionType::Bullet);//设置类型
	box1->AddLocalPosition({ 50,10 });
	box1->Deactivate();//种下前不参与碰撞，避免拖拽预览就攻击僵尸
}

void PineApple::Activate()
{
	BasePlant::Activate();
	box1->Activate();
}

void PineApple::BeginPlay()
{
	Sprite::BeginPlay();
	//添加碰撞事件
	box1->OnComponentBeginOverlap.AddDynamic(this, &PineApple::OnOverlap);
	box1->OnComponentEndOverlap.AddDynamic(this, &PineApple::EndOverlap);

	attackTimerHandle.Bind(0.5f, [this]() {if (attackTarget)attackTarget->GetDamage(damage); }, true);
	attackTimerHandle.Stop();


}

void PineApple::Update()
{
	Sprite::Update();

}

void PineApple::OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor)
{
	if (!IsPlanted())return;//拖拽预览中的种子不攻击
	if (otherComp->GetType() != CollisionType::Zombie)return;
	if (blood <= 0)return;//死亡过程中不再啃食
	if (otherActor == nullptr)return;

	overlapZombies.insert(otherActor);
	if (state == PineAppleState::Idle)
	{
		state = PineAppleState::Attack;
		ani->SetNode("attack");
		attackTarget = Cast<BaseZombie>(otherActor);
		attackTimerHandle.Continue();
	}
}

void PineApple::EndOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor)
{
	if (!IsPlanted())return;
	if (otherComp->GetType() != CollisionType::Zombie)return;
	if (blood <= 0)return;

	overlapZombies.erase(otherActor);

	if (overlapZombies.empty())
	{
		state = PineAppleState::Idle;
		ani->SetNode("idle");
		attackTarget = nullptr;
		attackTimerHandle.Stop();
	}
	else
	{
		attackTarget = Cast<BaseZombie>(*overlapZombies.begin());
	}
}
