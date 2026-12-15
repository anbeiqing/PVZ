#include "AlmanacLevel.h"
#include"AlmanacUI.h"
#include"GameStatic.h"

void AlmanacLevel::BeginPlay()
{
	AlmanacUI* ui = GameStatics::CreateUI<AlmanacUI>();
	if (ui) ui->AddToViewport();
}
