#include"BattleResultUI.h"
#include"GameStatic.h"

BattleResultUI::BattleResultUI()
{
	picture = AddWidget<Image>();
	picture->AttachTo(rootCanvas);
	picture->SetLayoutPattern(LayoutPattern::Center);
	picture->SetRelativePosition(Vector2D(0, 0));
	picture->SetSize(Vector2D(0, 0));
	picture->SetLayer(300);      //盖在战斗 UI（105/200）之上
	picture->SetTransprancy(0);
}

void BattleResultUI::Setup(bool win)
{
	if (!picture)return;
	//结算图片按原始尺寸居中显示
	if (win) {
		picture->LoadSprite("win");
		picture->SetSize(Vector2D(664, 536));
	}
	else {
		picture->LoadSprite("failure");
		picture->SetSize(Vector2D(564, 468));
	}
	picture->SetTransprancy(255);

	//5 秒后返回菜单（OpenLevel 只登记请求，真正切换在帧末）
	returnTimer.Bind(5.0, this, &BattleResultUI::ReturnToMenu);
}

void BattleResultUI::Update()
{
	UserInterface::Update();
}

void BattleResultUI::ReturnToMenu()
{
	GameStatics::OpenLevel("Menu");
}
