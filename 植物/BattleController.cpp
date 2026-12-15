#include "BattleController.h"
#include"Camera.h"
#include"sun.h"
#include"GameStatic.h"
#include"Math.h"
#include"BattleUI.h"
#include"LawnGrid.h"
#include"BaseZombie.h"
#include"Zombie.h"
#include"Hatzombie.h"
#include"Bucketzombie.h"
#include"naiwa.h"
#include"BattleResultUI.h"
#include<utility>
BattleController::BattleController()
{
	BattleUI* ui = GameStatics::CreateUI<BattleUI>();
	ui->AddToViewport();

	SunshineTimerHandle.Bind(12, this, &BattleController::ProduceSun, true, 7.5);
	//开局 15 秒后开始出现僵尸，之后每 3 秒一只；本局共 20 只（15 普通 + 2 路障 + 2 奶娃 + 1 铁桶）
	BuildSpawnQueue();
	ZombieSpawnHandle.Bind(SpawnInterval, this, &BattleController::ProduceZombie, true, FirstSpawnDelay);
}

void BattleController::SetupInputComponent(InputComponent* inputComponent)
{
	Controller::SetupInputComponent(inputComponent);

	inputComponent->SetMapping("Plant", KeyCode::VK_LButton);
	inputComponent->BindAction("Plant", InputType::Pressed, this, &BattleController::PlantSeed);

	inputComponent->SetMapping("BackToMenu", KeyCode::VK_Escape);
	inputComponent->BindAction("BackToMenu", InputType::Pressed, this, &BattleController::BackToMenu);
}

void BattleController::Update()
{
	
	Controller::Update();

	if (battleEnded)return;

	//失败判定：任意活着的僵尸越过草坪左边界（碰撞盒左边缘 <= 草坪左边缘 250 图素）
	for (BaseZombie* zombie : GameStatics::FindObjectsOfClass<BaseZombie>()) {
		if (!zombie || !zombie->IsAlive() || zombie->IsDead())continue;
		if (zombie->GetBoxWorldPosition().x <= LawnGrid::LawnPx) {
			EndBattle(false);
			return;
		}
	}

	if (OverallTimeHandle.GetDelay()>2.f && OverallTimeHandle.GetDelay() <= 5.f && GetWorldPosition().x<260) {
		AddLocalPosition(Vector2D(3.f, 0));

	}
	if(OverallTimeHandle.GetDelay()>7.f&&GetWorldPosition().x>=100.f){
		AddLocalPosition(Vector2D(-3.f, 0));
	}

	if (seedToPlant) {
		//碰撞盒在 BasePlant 构造时就已停用（Activate 才启用），这里不再每帧停用
		//本工程里 屏幕位置 = 对象位置 × 2 - 摄像机位置
		//（渲染器、碰撞盒都挂在 root 下，SceneComponent::GetWorldPosition 会把对象位置叠加两遍，
		//  这是既有约定，渲染与碰撞是一致的，不要在这里"修"掉）
		Vector2D mouse = GetCursorPosition();
		Vector2D cam = camera ? camera->GetCameraPosition() : Vector2D(0, 0);
		int col = -1, row = -1;
		if (LawnGrid::CellOfWorld(LawnGrid::ScreenToWorld(mouse, cam), col, row)) {
			//在草坪里：吸附到格子（居中显示）
			targetCol = col;
			targetRow = row;
			Vector2D pos = LawnGrid::PlantPosition(col, row, seedToPlant->GetRenderSize());
			pos = pos + seedToPlant->GetGridOffset();
			seedToPlant->SetLocalPosition(pos);
		}
		else {
			//草坪外：不吸附，种子继续跟着鼠标走
			targetCol = targetRow = -1;
			//反解：让贴图中心落在鼠标下，对象位置 = (鼠标 + 摄像机 - 贴图尺寸/2) / 2
			Vector2D half = seedToPlant->GetRenderSize() * 0.5f;
			seedToPlant->SetLocalPosition(Vector2D((mouse.x + cam.x - half.x) * 0.5f,
				(mouse.y + cam.y - half.y) * 0.5f));
		}
	}
	//兜底：格子里如果有已经被销毁的植物，腾出来
	LawnGrid::Get().ReleaseDead();
}

void BattleController::Shake()
{
	/*camera->ShakeCamera(10,1);*/
}

void BattleController::MoveRight()
{
	AddLocalPosition(Vector2D(100.f, 0));
}


void BattleController::PlantSeed()
{
	if (battleEnded)return;
	if (shovelMode) {
		DigPlant();//持铲时左键 = 铲除
		return;
	}
	if (!seedToPlant)return;
	//草坪外或者格子已被占用：什么都不做，种子继续跟手
	if (targetCol < 0 || targetRow < 0)return;
	if (!LawnGrid::Get().IsFree(targetCol, targetRow))return;
	seedToPlant->SetCell(targetCol, targetRow);
	seedToPlant->Activate();
	sunshineNum -= seedToPlant->GetCost();
	LawnGrid::Get().Occupy(targetCol, targetRow, seedToPlant);
	seedToPlant = nullptr;
	targetCol = targetRow = -1;
	pendingSeedCost = 0;
}

void BattleController::SetShovelMode(bool on)
{
	if (battleEnded)return;
	if (shovelMode == on)return;
	shovelMode = on;
	if (shovelMode && seedToPlant) {
		//切到铲子时取消正在拖拽的种子：退回阳光并销毁预览对象
		sunshineNum += pendingSeedCost;
		pendingSeedCost = 0;
		seedToPlant->Destory();
		seedToPlant = nullptr;
		targetCol = targetRow = -1;
	}
}

void BattleController::DigPlant()
{
	if (battleEnded)return;
	if (!shovelMode)return;
	//鼠标 -> 草坪格子：铲除只能发生在已种下植物的格子上
	Vector2D mouse = GetCursorPosition();
	Vector2D cam = camera ? camera->GetCameraPosition() : Vector2D(0, 0);
	int col = -1, row = -1;
	if (!LawnGrid::CellOfWorld(LawnGrid::ScreenToWorld(mouse, cam), col, row))return;
	BasePlant* plant = LawnGrid::Get().GetPlant(col, row);
	if (!plant)return;
	plant->Dig();//内部会腾出格子并标记死亡，下一帧 World::Update 统一 delete
	SetShovelMode(false);//铲完收起铲子
}

void BattleController::BackToMenu()
{
	GameStatics::OpenLevel("Menu");
}

void BattleController::ProduceSun()
{
	Sun* sunshine = GameStatics::CreateObject<Sun>(Vector2D(Math::RandInt(100, 700), 0));
	if (sunshine)sunshine->Fall(Math::RandInt(250, 550));
}

void BattleController::BuildSpawnQueue()
{
	spawnQueue.clear();
	spawnQueue.reserve(WinKillCount);
	for (int i = 0; i < 15; ++i)spawnQueue.push_back(ZombieKind::Normal);
	for (int i = 0; i < 2; ++i)spawnQueue.push_back(ZombieKind::Hat);
	for (int i = 0; i < 2; ++i)spawnQueue.push_back(ZombieKind::Naiwa);
	spawnQueue.push_back(ZombieKind::Bucket);

	//洗牌：出场比例固定，顺序随机
	for (std::size_t i = spawnQueue.size(); i > 1; --i)
	{
		std::size_t j = (std::size_t)Math::RandInt(0, (int)i - 1);
		std::swap(spawnQueue[i - 1], spawnQueue[j]);
	}
	spawnIndex = 0;
}

void BattleController::ProduceZombie()
{
	if (battleEnded)return;
	if (spawnIndex >= spawnQueue.size()) {
		ZombieSpawnHandle.Stop();//全部生成完毕，本局不再刷僵尸
		return;
	}

	//按出场表生成对应类型的僵尸，随机挑一行；位置 y 由 SetLane 对齐行中线
	int row = Math::RandInt(0, LawnGrid::RowCount - 1);
	BaseZombie* zombie = nullptr;
	switch (spawnQueue[spawnIndex])
	{
	case ZombieKind::Normal:
		zombie = GameStatics::CreateObject<Zombie>(Vector2D(500, 0));
		break;
	case ZombieKind::Hat:
		zombie = GameStatics::CreateObject<HatZombie>(Vector2D(500, 0));
		break;
	case ZombieKind::Bucket:
		zombie = GameStatics::CreateObject<BucketZombie>(Vector2D(500, 0));
		break;
	case ZombieKind::Naiwa:
		zombie = GameStatics::CreateObject<Naiwa>(Vector2D(500, 0));
		break;
	default:
		break;
	}
	if (zombie)zombie->SetLane(row);

	++spawnIndex;
	if (spawnIndex >= spawnQueue.size())ZombieSpawnHandle.Stop();//全部生成完毕，本局不再刷僵尸
}

void BattleController::OnZombieKilled()
{
	if (battleEnded)return;
	killedZombies++;
	if (killedZombies >= WinKillCount)EndBattle(true);
}

void BattleController::EndBattle(bool win)
{
	if (battleEnded)return;
	battleEnded = true;
	//停止刷僵尸与天降阳光，收掉手里的种子并退回阳光
	ZombieSpawnHandle.Stop();
	SunshineTimerHandle.Stop();
	if (seedToPlant) {
		sunshineNum += pendingSeedCost;
		pendingSeedCost = 0;
		seedToPlant->Destory();
		seedToPlant = nullptr;
		targetCol = targetRow = -1;
	}
	if (BattleResultUI* ui = GameStatics::CreateUI<BattleResultUI>()) {
		ui->Setup(win);
		ui->AddToViewport();
	}
}

