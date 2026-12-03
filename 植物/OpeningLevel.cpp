#include"OpeningLevel.h"
#include"GameStatic.h"
#include"OpeningUI.h"
#include"AudioManager.h"

void OpeningLevel::BeginPlay()
{
	//纯 UI 关：没有控制器、没有相机（和菜单关一样靠 World::Input 刷鼠标）
	if (OpeningUI* ui = GameStatics::CreateUI<OpeningUI>())ui->AddToViewport();

	AudioManager::Get().PlayBGM("res/sounds/start.MP3", false);
}

void OpeningLevel::EndPlay()
{
	
	AudioManager::Get().StopBGM();
}