#pragma once

#include"Sprite.h"
#include"Collider.h"
#include"Animator.h"

//植物基类
class BasePlant :public Sprite
{
	friend class BattleController;
protected:
	SpriteRenderer* renderer;
	BoxCollider* box;
	Animator* ani;

	float blood = 300;
	int cost = 0;
	int cellCol = -1, cellRow = -1;//种在哪个格子（-1 = 未种下或已释放）
	bool planted = false;//是否已经真正种下（false = 拖拽预览中，不允许干活）
public:
	BasePlant();
	void GetDamage(float dmg);
	//铲除：立刻腾出格子并进入销毁流程（与被打死不同，没有死亡动画）
	void Dig();
	virtual void BeginPlay()override;
	virtual void Activate();
	bool IsPlanted()const { return planted; }
	int GetCellRow()const { return cellRow; }
	int GetCost()const { return cost; }
	//当前这一帧的贴图尺寸（跟随光标摆放植物时用来对齐中心点）
	Vector2D GetRenderSize()const;
	//落位后记录所在格子
	void SetCell(int col, int row) { cellCol = col; cellRow = row; }
	void ClearCell() { cellCol = cellRow = -1; }
	//特殊植物的网格微调偏移（对象位置单位），默认不偏移
	virtual Vector2D GetGridOffset()const { return Vector2D(0.f, 0.f); }
};

