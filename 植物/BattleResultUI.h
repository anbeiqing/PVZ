#pragma once
#include"UserInterface.h"
#include"Timer.h"

//战斗结算画面：胜利/失败图片覆盖在画面上，5 秒后自动回到菜单
class BattleResultUI final : public UserInterface
{
	Timer returnTimer;
	Image* picture = nullptr;
public:
	BattleResultUI();
	//win=true 显示 win.png，否则显示 failure.png，并开始 5 秒倒计时
	void Setup(bool win);
	void ReturnToMenu();
	virtual void Update() override;
};
