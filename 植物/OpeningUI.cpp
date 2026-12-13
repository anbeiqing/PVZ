#include"OpeningUI.h"
#include"GameStatic.h"
#include"InputComponent.h"   //IsMouseButtonPressed
#include<windows.h>          //GetAsyncKeyState
#include"SpriteRenderer.h"

OpeningUI::OpeningUI()
{
	startTime = std::chrono::steady_clock::now();

	Logo = AddWidget<Image>();
	Logo->AttachTo(rootCanvas);
	Logo->SetLayoutPattern(LayoutPattern::Center);
	Logo->SetRelativePosition(Vector2D(0, 0));
	Logo->SetSize(Vector2D(800, 600));  
	Logo->LoadSprite("logo");
	Logo->SetTransprancy(1);             //一开始全透明，就是"黑场"
	Logo->SetLayer(0);
}

void OpeningUI::Update()
{
	//父类必须调，否则 Widget 的贴图裁剪区不更新
	UserInterface::Update();

	float t = (float)std::chrono::duration<double>(std::chrono::steady_clock::now() - startTime).count();

	//任意时刻可跳过：鼠标左键 / 空格 / ESC / 回车
	if (t > SkipGuardTime)
	{
		bool skip = InputComponent::IsMouseButtonPressed()
			|| (GetAsyncKeyState(VK_SPACE) & 0x8000)
			|| (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
			|| (GetAsyncKeyState(VK_RETURN) & 0x8000);
		if (skip)
		{
			//和菜单一样：这里只登记请求，真正切场景在帧末 ApplyPendingLevel
			GameStatics::OpenLevel("Menu");
			return;
		}
	}

	if (t < FadeInTime)
		Logo->SetTransprancy((BYTE)(255 * t / FadeInTime));
	else if (t < HoldTime)
		Logo->SetTransprancy(255);
	else if (t < FadeOutTime)
		Logo->SetTransprancy((BYTE)(255 * (1 - (t - HoldTime) / (FadeOutTime - HoldTime))));
	else
		GameStatics::OpenLevel("Menu");
}