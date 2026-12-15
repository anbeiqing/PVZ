#pragma once
#include"UserInterface.h"
#include<vector>
#include<string>

//图鉴界面：左侧是条目列表，右侧显示当前选中条目的详情
class AlmanacUI final : public UserInterface
{
public:
	struct Entry
	{
		std::string name;//名称
		std::string icon;//imagepool 里的贴图名
		std::string stats;//数值（阳光、冷却、血量、伤害等）
		std::string desc;//多行介绍，\n 换行
	};

private:
	static constexpr int ItemSlots = 6;

	std::vector<Entry> plants;
	std::vector<Entry> zombies;

	int category = 0;//0 = 植物，1 = 僵尸
	int selected = 0;

	Image* background = nullptr;
	Image* veil = nullptr;
	Image* leftPanel = nullptr;
	Image* rightPanel = nullptr;

	Text* title = nullptr;

	Button* plantTab = nullptr;
	Button* zombieTab = nullptr;
	Text* plantTabLabel = nullptr;
	Text* zombieTabLabel = nullptr;

	Button* backButton = nullptr;
	Text* backLabel = nullptr;

	Button* itemButtons[ItemSlots] = {};
	Text* itemLabels[ItemSlots] = {};

	Text* detailName = nullptr;
	Image* detailIcon = nullptr;
	Text* detailStats = nullptr;
	Text* detailDesc = nullptr;
	Text* detailTip = nullptr;

	void InitData();
	void BuildUI();
	void ShowCategory(int newCategory);
	void RefreshItems();
	void RefreshDetail();
	void RefreshTabs();

	void OnItemClicked(int slot);
	void OnPlantTabClicked();
	void OnZombieTabClicked();
	void OnBackClicked();

public:
	AlmanacUI();
	virtual void Update() override;
};
