#pragma once
#include"Sprite.h"
#include"Animator.h"
#include"Collider.h"
#include"BasePlant.h"
#include"Timer.h"


class BaseZombie :public Sprite
{
	enum class ZombieState
	{
		Walk,Standing
	}state = ZombieState::Walk;//必须初始化，否则移动/吃植物判断读到垃圾值
	Timer eatTimerHandle;
protected:
	AnimationDelegate dieEvent;
	SpriteRenderer* renderer;
	BoxCollider* box;
	Animator* ani;

	Animation walk;
	Animation eat;
	Animation die;

	float speed =0.08f;
	float blood = 190;
	float damage=50;

	std::unordered_set<Object*>overlapPlants;
	BasePlant* eatingPlant = nullptr;
	int lane = -1;//所在行（0..4，-1 = 未确定）
public:
	BaseZombie();
	virtual void BeginPlay() override;
	void Update();

	//受到伤害：扣血、闪烁，血量归零后销毁
	void GetDamage(float dmg);

	//所在行
	int GetLane()const { return lane; }
	//是否已死亡（血量为 0，正在播死亡动画）
	bool IsDead()const { return blood <= 0; }
	//碰撞盒的世界坐标（左上角），用于判断是否走到草坪左边
	Vector2D GetBoxWorldPosition()const { return box->GetWorldPosition(); }
	//创建后调用：按碰撞盒中心算出所在行并对齐到行中线
	void InitRow();
	//设置所在行并对齐 y（碰撞盒中心落在该行中线）
	void SetLane(int row);
	//这一行、在 rightOfX 右侧是否还有活着的僵尸（豌豆射手按行射击用）
	static bool HasZombieInRow(int row, float rightOfX);

	virtual void OnOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
	virtual void EndOverlap(Collider* overlapComp, Collider* otherComp, Object* otherActor);
};
