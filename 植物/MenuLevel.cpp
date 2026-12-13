#include "MenuLevel.h"
#include"MenuUI.h"
#include"GameStatic.h"
#include"AudioManager.h"

MenuLevel::MenuLevel() {}
void MenuLevel::Update() {}
void MenuLevel::BeginPlay()  
{
	MenuUI* ui = GameStatics::CreateUI<MenuUI>();
	if (ui) ui->AddToViewport();
	AudioManager::Get().PlayBGM("res/sounds/naiwjinxingqu.mp3", true);
}
