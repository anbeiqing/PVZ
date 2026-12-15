#pragma once
#include"UserInterface.h"


class BattleUI :public UserInterface
{
	Image* SeedBank;
	HorizontalPanel* Panel;
	Text* Sunshine;
	Button* Shovel;//铲子按钮
	Image* ShovelCursor;//铲除模式下跟着鼠标走的铲子
	void OnShovelClicked();
public:
	BattleUI();
	void Update();
};
