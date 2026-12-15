#pragma once
#include"coreMinimal.h"

class BasePlant;

//草坪网格：9 列 x 5 行。
//坐标约定（本工程既有）：背景图素坐标 = 世界坐标 * 2，屏幕 = 对象位置 * 2 - 相机。
//所以吸附计算全部在世界坐标里做，与相机怎么移动无关。
class LawnGrid
{
public:
	static constexpr int ColCount = 9;
	static constexpr int RowCount = 5;
	//背景图 bg5.jpg 里草坪左上角（图素）和一格尺寸（图素），实测值
	static constexpr float LawnPx = 250.f;
	static constexpr float LawnPy = 65.f;
	static constexpr float CellPxW = 82.f;
	static constexpr float CellPxH = 100.f;
	//换算到世界坐标
	static constexpr float CellW = CellPxW * 0.5f;
	static constexpr float CellH = CellPxH * 0.5f;

	static LawnGrid& Get();

	//世界坐标 -> 格子；返回 false 表示不在草坪里
	static bool CellOfWorld(const Vector2D& world, int& col, int& row);
	//对象坐标 y -> 行号；不在草坪内返回 -1
	static int RowOfWorldY(float worldY);
	//屏幕坐标 -> 世界坐标
	static Vector2D ScreenToWorld(const Vector2D& screen, const Vector2D& cam);
	//格子左上角的世界坐标
	static Vector2D CellCorner(int col, int row);
	//把植物摆到格子里的位置：贴图水平居中 + 垂直居中
	static Vector2D PlantPosition(int col, int row, const Vector2D& renderSize);

	bool InRange(int col, int row) const;
	bool IsFree(int col, int row) const;
	BasePlant* GetPlant(int col, int row) const;
	//占据格子；该格已被占用时返回 false
	bool Occupy(int col, int row, BasePlant* plant);
	//释放这株植物所在的格子（传 nullptr 安全）
	void Release(BasePlant* plant);
	//每帧调用：格子里的植物已被销毁（IsAlive 为 false）就腾空
	void ReleaseDead();
	void Clear();
private:
	BasePlant* cells[RowCount][ColCount] = {};
};
