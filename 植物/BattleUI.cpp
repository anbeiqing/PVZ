#include "BattleUI.h"
#include"SeedUI.h"
#include"BattleController.h"
#include"GameStatic.h"

BattleUI::BattleUI()
{
	SeedBank = AddWidget<Image>();
	SeedBank->AttachTo(rootCanvas);
	SeedBank->SetLayoutPattern(LayoutPattern::MiddleTop);
	SeedBank->SetRelativePosition(Vector2D(-130, 45));
	SeedBank->SetSize(Vector2D(530, 91));
	SeedBank->LoadSprite("seedbank");
	//UI 必须画在背景之上：Layers 按图层号从小到大渲染，背景渲染器是 0 层，
	//这里原来用 -3/-2，等于把整个种子银行画到了背景下面，所以"加了但不显示"
	SeedBank->SetLayer(100);

	Panel = AddWidget<HorizontalPanel>();
	Panel->AttachTo(SeedBank);
	Panel->SetLayoutPattern(LayoutPattern::Center);
	Panel->SetRelativePosition(Vector2D(33, 0));
	Panel->SetUnitSize(Vector2D(54, 77));
	Panel->SetSpacing(2);
	Panel->SetLayer(101);

	Sunshine = AddWidget<Text>();
	Sunshine->AttachTo(SeedBank);
	Sunshine->SetRelativePosition(Vector2D(38, 77));
	Sunshine->SetLayer(105);

	//铲子按钮：挂在种子银行右端外侧，点击进入/取消铲除模式
	Shovel = AddWidget<Button>();
	Shovel->AttachTo(SeedBank);
	Shovel->SetLayoutPattern(LayoutPattern::Center);
	Shovel->SetRelativePosition(Vector2D(310, 0));
	Shovel->SetSize(Vector2D(64, 64));
	Shovel->LoadNormalPicture("shovel");
	Shovel->SetLayer(110);
	Shovel->SetInfoBox(true);
	Shovel->SetInfoText("铲子");
	Shovel->OnMousePressedBegin.AddDynamic(this, &BattleUI::OnShovelClicked);

	//铲除模式下显示在鼠标位置的铲子（平时 alpha=0 不可见）
	ShovelCursor = AddWidget<Image>();
	ShovelCursor->AttachTo(rootCanvas);
	ShovelCursor->SetLayoutPattern(LayoutPattern::Center);
	ShovelCursor->SetSize(Vector2D(64, 64));
	ShovelCursor->LoadSprite("shovel");
	ShovelCursor->SetLayer(200);
	ShovelCursor->SetTransprancy(0);

	for (int i = 0; i < 8; i++)
	{
		SeedUI* ui = GameStatics::CreateUI<SeedUI>();
		ui->Init(i);
		Panel->AddMember(ui);
	}
}

void BattleUI::OnShovelClicked()
{
	if (BattleController* pController = Cast<BattleController>(GameStatics::GetController()))
		pController->ToggleShovel();
}

void BattleUI::Update()
{
	UserInterface::Update();

	if (BattleController* pController = Cast<BattleController>(GameStatics::GetController()))
	{
		Sunshine->SetText(std::to_string(pController->GetSunshineNum()), 4);

		const bool shovelMode = pController->IsShovelMode();
		//选中铲子时按钮变淡，鼠标处显示一把跟随的铲子
		Shovel->SetTransprancy(shovelMode ? 120 : 255);
		ShovelCursor->SetTransprancy(shovelMode ? 255 : 0);
		if (shovelMode) {
			Vector2D mouse = pController->GetCursorPosition();
			ShovelCursor->SetRelativePosition(mouse - Vector2D(WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.5f));
		}
	}
}
