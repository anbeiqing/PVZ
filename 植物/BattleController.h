#pragma once
#include"Controller.h"
#include"Timer.h"
#include"BasePlant.h"
class BattleController :public Controller {

	friend class SeedUI;

	Timer OverallTimeHandle;

	Timer SunshineTimerHandle;
	Timer ShakeTimeHandle;
	Timer ZombieSpawnHandle;
	int sunshineNum = 500;//阳光数，初始值对齐原作

	BasePlant* seedToPlant = nullptr;
	int targetCol = -1, targetRow = -1;//拖拽时种子吸附到的格子；-1 = 不在草坪上
	bool shovelMode = false;//是否处于铲除模式
	int pendingSeedCost = 0;//正在拖拽的种子已扣的阳光，取消时原样退回
	bool battleEnded = false;//已经分出胜负，结算图显示中
	int killedZombies = 0;//已击杀僵尸数
public:
	BattleController();

	virtual void SetupInputComponent(InputComponent* inputComponent)override;
	void Update()override;

	void Shake();
	void MoveRight();

	//阳光计数
	int GetSunshineNum()const { return sunshineNum; }
	void SetSunshineNum(int num) { sunshineNum = num; }
	void AddSunshineNum(int num) { sunshineNum += num; }
	void PlantSeed();
	//铲子
	bool IsShovelMode()const { return shovelMode; }
	void SetShovelMode(bool on);
	void ToggleShovel() { SetShovelMode(!shovelMode); }
	void DigPlant();
	void BackToMenu();
	//天上掉阳光
	void ProduceSun();

	void ProduceZombie();

	//胜负
	static constexpr int WinKillCount = 20;//击杀数达到即胜利
	bool IsBattleEnded()const { return battleEnded; }
	int GetKilledZombies()const { return killedZombies; }
	void OnZombieKilled();
	void EndBattle(bool win);
};
