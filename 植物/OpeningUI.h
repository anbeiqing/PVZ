#pragma once
#include"UserInterface.h"
#include<chrono>



//开场：黑场 → PopCap Logo 淡入 → 停留 → 淡出 → 切菜单
class OpeningUI final : public UserInterface
{
	//时间轴（秒），想调快慢只改这三个数
	static constexpr float FadeInTime = 2.6f;    //0 → FadeInTime：淡入
	static constexpr float HoldTime = 3.6f;      //淡入完成 → HoldTime：停留
	static constexpr float FadeOutTime = 4.2f;   //HoldTime → FadeOutTime：淡出，之后切菜单
	static constexpr float SkipGuardTime = 0.35f;//刚进关这段时间内的按键当作残留，不跳过

	std::chrono::steady_clock::time_point startTime;

public:
	OpeningUI();
	virtual void Update() override;

	Image* Logo = nullptr;
	
};
