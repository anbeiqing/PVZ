#include "LawnGrid.h"
#include "BasePlant.h"

LawnGrid& LawnGrid::Get()
{
	static LawnGrid instance;
	return instance;
}

bool LawnGrid::CellOfWorld(const Vector2D& world, int& col, int& row)
{
	//世界 -> 图素，再按 82x100 切格
	float px = world.x * 2.f;
	float py = world.y * 2.f;
	float rx = (px - LawnPx) / CellPxW;
	float ry = (py - LawnPy) / CellPxH;
	if (rx < 0.f || ry < 0.f)return false;
	col = int(rx);
	row = int(ry);
	return col >= 0 && col < ColCount && row >= 0 && row < RowCount;
}

int LawnGrid::RowOfWorldY(float worldY)
{
	float py = worldY * 2.f;
	if (py < LawnPy)return -1;
	int row = int((py - LawnPy) / CellPxH);
	return (row >= 0 && row < RowCount) ? row : -1;
}

Vector2D LawnGrid::ScreenToWorld(const Vector2D& screen, const Vector2D& cam)
{
	//屏幕 = 世界 * 2 - 相机  =>  世界 = (屏幕 + 相机) / 2
	return Vector2D((screen.x + cam.x) * 0.5f, (screen.y + cam.y) * 0.5f);
}

Vector2D LawnGrid::CellCorner(int col, int row)
{
	return Vector2D(LawnPx * 0.5f + col * CellW, LawnPy * 0.5f + row * CellH);
}

Vector2D LawnGrid::PlantPosition(int col, int row, const Vector2D& renderSize)
{
	//对象位置锚在贴图左上角；贴图世界尺寸 = 像素尺寸的一半
	//让贴图中心与格子中心重合：pos = 格子左上角 + (格宽 - 贴图世界宽) / 2
	Vector2D corner = CellCorner(col, row);
	return Vector2D(corner.x + (CellW - renderSize.x * 0.5f) * 0.5f,
		corner.y + (CellH - renderSize.y * 0.5f) * 0.5f);
}

bool LawnGrid::InRange(int col, int row) const
{
	return col >= 0 && col < ColCount && row >= 0 && row < RowCount;
}

bool LawnGrid::IsFree(int col, int row) const
{
	return InRange(col, row) && cells[row][col] == nullptr;
}

BasePlant* LawnGrid::GetPlant(int col, int row) const
{
	if (!InRange(col, row))return nullptr;
	return cells[row][col];
}

bool LawnGrid::Occupy(int col, int row, BasePlant* plant)
{
	if (!plant || !IsFree(col, row))return false;
	cells[row][col] = plant;
	return true;
}

void LawnGrid::Release(BasePlant* plant)
{
	if (!plant)return;
	for (int r = 0; r < RowCount; ++r)
		for (int c = 0; c < ColCount; ++c)
			if (cells[r][c] == plant) {
				cells[r][c] = nullptr;
				plant->ClearCell();
				return;
			}
}

void LawnGrid::ReleaseDead()
{
	for (int r = 0; r < RowCount; ++r)
		for (int c = 0; c < ColCount; ++c)
			if (cells[r][c] && !cells[r][c]->IsAlive())
				cells[r][c] = nullptr;
}

void LawnGrid::Clear()
{
	for (int r = 0; r < RowCount; ++r)
		for (int c = 0; c < ColCount; ++c)
			cells[r][c] = nullptr;
}
