#include "BasePlant.h"
#include"LawnGrid.h"



BasePlant::BasePlant()
{
	renderer = GetComponentByClass<SpriteRenderer>();
	renderer->SetLayer(2);
	box = ConstructComponent<BoxCollider>();
	box->SetAttachTo(root);
	box->SetSize({50,75});
	box->SetType(CollisionType::Plant);//设置为植物类型，僵尸才能与它产生碰撞
	ani = ConstructComponent<Animator>();
	//种子刚创建时只是拖拽预览：动画和碰撞先停用，真正种下（Activate）后才开始工作
	ani->Deactivate();
	box->Deactivate();
}

Vector2D BasePlant::GetRenderSize()const
{
	//动画播放时 renderer 的 sprite 会被 Animator 每帧换成"当前帧"图片，尺寸才是真实的一帧；
	
	if (ani) {
		if (IMAGE* frame = ani->GetCurrentImage()) {
			return Vector2D(float(frame->getwidth()), float(frame->getheight()));
		}
	}
	return renderer ? renderer->GetSpriteSize() : Vector2D(0, 0);
}

void BasePlant::GetDamage(float dmg)
{
	if (blood <= 0)return;//已进入死亡流程，忽略后续伤害（与 BaseZombie::GetDamage 一致）
	blood -= dmg;
	Blink();//受击闪烁
	if (blood <= 0) {
		LawnGrid::Get().Release(this);//立刻腾出格子，避免格子里留下悬空指针
		Destory();
	}
}

void BasePlant::Dig()
{
	if (blood <= 0)return;//已在死亡流程中
	blood = 0;//标记已死，防止僵尸同一帧再触发一次伤害/销毁
	LawnGrid::Get().Release(this);//立刻腾出格子
	Destory();
}

void BasePlant::BeginPlay()
{
	Sprite::BeginPlay();
}

void BasePlant::Activate()
{
	planted = true;
	ani->Activate();
	box->Activate();
}
