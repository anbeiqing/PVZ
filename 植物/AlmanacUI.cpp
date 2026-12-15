#include"AlmanacUI.h"
#include"GameStatic.h"

namespace
{
	//屏幕坐标（800x600 客户区）转成 rootCanvas 中心坐标系
	Vector2D CanvasPos(float sx, float sy)
	{
		return Vector2D(sx - WIN_WIDTH * 0.5f, sy - WIN_HEIGHT * 0.5f);
	}

	//把多行文本每一行用空格补齐到固定字节宽度，
	//这样左对齐绘制时每条介绍的左边界都一致（中文在 GBK 下占 2 字节）
	std::string PadLines(const std::string& text, std::size_t targetBytes)
	{
		std::string result;
		std::size_t begin = 0;
		while (true)
		{
			std::size_t end = text.find('\n', begin);
			std::string line = (end == std::string::npos) ? text.substr(begin) : text.substr(begin, end - begin);
			if (line.size() < targetBytes)line.append(targetBytes - line.size(), ' ');
			result += line;
			if (end == std::string::npos)break;
			result += '\n';
			begin = end + 1;
		}
		return result;
	}
}

AlmanacUI::AlmanacUI()
{
	InitData();
	BuildUI();
	ShowCategory(0);
}

void AlmanacUI::InitData()
{
	plants = {
		{ "豌豆射手", "card1",
		  "阳光 100   冷却 5 秒   血量 300",
		  "种下后会自动攻击同一行前方的僵尸。\n每次射出一颗豌豆，造成 20 点伤害。\n价格便宜、冷却快，是防线的主力。" },
		{ "向日葵", "card2",
		  "阳光 50   冷却 5 秒   血量 300",
		  "种下后约 8 秒产出第一颗阳光，\n之后约每 20 秒产出一次。\n点击掉落的阳光即可拾取，每颗 +25 阳光。" },
		{ "坚果", "card4",
		  "阳光 50   冷却 30 秒   血量 4000",
		  "高血量的防御型植物，用来挡住僵尸。\n血量降低时会切换受损外观（共 3 个阶段）。\n本身不会攻击，适合放在前排拖延。" },
		{ "土豆地雷", "card5",
		  "阳光 25   冷却 3 秒   血量 300",
		  "种下后静静等待僵尸踩上来。\n僵尸接触时立即爆炸，对触发的僵尸\n造成 600 点伤害，爆炸动画约 1.1 秒，\n随后消失。每次爆炸只伤害触发的那只僵尸。" },
		{ "菠萝吹雪", "card6",
		  "阳光 175   冷却 5 秒   血量 300",
		  "菠萝吹雪会持续攻击前方区域的僵尸。\n每 0.5 秒对一只范围内的僵尸造成 15 点伤害；\n僵尸离开攻击范围后会自动寻找下一个目标。" },
		{ "双发射手", "card8",
		  "阳光 200   冷却 5 秒   血量 300",
		  "一次攻击连发两颗豌豆，每颗造成 20 点伤害。\n只有同一行前方有僵尸时才会开火。\n相比豌豆射手，火力与价格都更高。" }
	};

	zombies = {
		{ "普通僵尸", "zombie_normal",
		  "血量 190   啃食 50 / 0.5 秒",
		  "最基础的僵尸，沿着所在的行向左前进。\n遇到植物会停下啃食，每 0.5 秒造成 50 点伤害。\n血量归零后播放死亡动画并消失。" },
		{ "路障僵尸", "zombie_hat",
		  "血量 430   啃食 50 / 0.5 秒",
		  "头戴路障的僵尸，血量比普通僵尸更高。\n血量降到 200 以下时路障掉落，\n改用普通僵尸的行走与啃食动画。" },
		{ "铁桶僵尸", "zombie_bucket",
		  "血量 690   啃食 50 / 0.5 秒",
		  "头戴铁桶的僵尸，是四种僵尸中最耐打的。\n血量降到 200 以下时铁桶掉落，\n改用普通僵尸的行走与啃食动画。" },
		{ "奶娃僵尸", "zombie_naiwa",
		  "血量 190   啃食 50 / 0.5 秒",
		  "特殊外观的僵尸，有独立的行走和啃食动画。\n血量与伤害和普通僵尸相同，没有额外护甲。" }
	};
}

void AlmanacUI::BuildUI()
{
	auto makeImage = [this](const std::string& sprite, float sx, float sy, float w, float h, int layer, BYTE alpha) -> Image*
	{
		Image* img = AddWidget<Image>();
		img->AttachTo(rootCanvas);
		img->SetLayoutPattern(LayoutPattern::Center);
		img->SetRelativePosition(CanvasPos(sx, sy));
		img->SetSize(Vector2D(w, h));
		img->LoadSprite(sprite);
		img->SetTransprancy(alpha);
		img->SetLayer(layer);
		return img;
	};
	auto makeText = [this](const std::string& content, int fontSize, float sx, float sy, int layer, CharactersPattern pattern = CharactersPattern::Middle) -> Text*
	{
		Text* text = AddWidget<Text>();
		text->AttachTo(rootCanvas);
		text->SetLayoutPattern(LayoutPattern::Center);
		text->SetRelativePosition(CanvasPos(sx, sy));
		text->SetPattern(pattern);
		text->SetText(content, fontSize);
		text->SetLayer(layer);
		return text;
	};
	auto makeButton = [this](float sx, float sy, float w, float h, int layer) -> Button*
	{
		Button* button = AddWidget<Button>();
		button->AttachTo(rootCanvas);
		button->SetLayoutPattern(LayoutPattern::Center);
		button->SetRelativePosition(CanvasPos(sx, sy));
		button->SetSize(Vector2D(w, h));
		button->SetLayer(layer);
		return button;
	};

	//底图 + 半透明遮罩：复用菜单的 800x600 背景
	background = makeImage("surface", 400, 300, 800, 600, 0, 255);
	veil = makeImage("black", 400, 300, 800, 600, 1, 120);

	//左右两块半透明面板
	leftPanel = makeImage("black", 160, 350, 290, 464, 5, 185);
	rightPanel = makeImage("black", 550, 350, 470, 464, 5, 185);

	title = makeText("$7植物与僵尸图鉴", 6, 400, 30, 10);

	//分类标签
	plantTab = makeButton(90, 79, 113, 41, 20);
	plantTab->LoadNormalPicture("menu_button");
	plantTab->LoadClickPicture("menu_button");
	plantTab->OnMousePressedBegin.AddDynamic(this, &AlmanacUI::OnPlantTabClicked);
	plantTabLabel = makeText("$0植物", 3, 90, 79, 21);

	zombieTab = makeButton(220, 79, 113, 41, 20);
	zombieTab->LoadNormalPicture("menu_button");
	zombieTab->LoadClickPicture("menu_button");
	zombieTab->OnMousePressedBegin.AddDynamic(this, &AlmanacUI::OnZombieTabClicked);
	zombieTabLabel = makeText("$0僵尸", 3, 220, 79, 21);

	//返回主菜单
	backButton = makeButton(735, 79, 113, 41, 20);
	backButton->LoadNormalPicture("menu_button");
	backButton->LoadClickPicture("menu_button");
	backButton->OnMousePressedBegin.AddDynamic(this, &AlmanacUI::OnBackClicked);
	backLabel = makeText("$0返回", 3, 735, 79, 21);

	//左侧条目：6 个固定槽位，按当前分类动态填内容
	for (int i = 0; i < ItemSlots; i++)
	{
		itemButtons[i] = makeButton(-1000, -1000, 72, 103, 22);
		itemButtons[i]->SetTransprancy(0);
		itemButtons[i]->OnMousePressedBegin.Add([this, i]() { OnItemClicked(i); });
		itemLabels[i] = makeText("", 3, -1000, -1000, 23);
	}

	//右侧详情
	detailIcon = AddWidget<Image>();
	detailIcon->AttachTo(rootCanvas);
	detailIcon->SetLayoutPattern(LayoutPattern::Center);
	detailIcon->SetRelativePosition(CanvasPos(550, 248));
	detailIcon->SetSize(Vector2D(110, 157));
	detailIcon->SetLayer(30);

	detailName = makeText("", 5, 550, 148, 31);
	detailStats = makeText("", 3, 550, 348, 31);
	detailDesc = makeText("", 3, 550, 430, 31, CharactersPattern::left);
	detailTip = makeText("$2击退 20 只僵尸即可获胜\n$2有僵尸走到草坪最左侧则失败", 3, 550, 542, 31);
}

void AlmanacUI::ShowCategory(int newCategory)
{
	category = newCategory;
	selected = 0;
	RefreshTabs();
	RefreshItems();
	RefreshDetail();
}

void AlmanacUI::RefreshTabs()
{
	plantTabLabel->SetText(category == 0 ? "$7植物" : "$0植物", 3);
	zombieTabLabel->SetText(category == 1 ? "$7僵尸" : "$0僵尸", 3);
	plantTab->SetTransprancy(category == 0 ? 255 : 180);
	zombieTab->SetTransprancy(category == 1 ? 255 : 180);
}

void AlmanacUI::RefreshItems()
{
	static const float columnX[2] = { 85, 235 };
	static const float plantRowY[3] = { 190, 318, 446 };
	static const float zombieRowY[2] = { 236, 410 };

	const std::vector<Entry>& entries = (category == 0) ? plants : zombies;
	for (int i = 0; i < ItemSlots; i++)
	{
		if (i >= (int)entries.size())
		{
			//本分类没有这么多条目：把按钮和名字都移出屏幕，避免仍能点到
			itemButtons[i]->SetTransprancy(0);
			itemButtons[i]->SetRelativePosition(CanvasPos(-1000, -1000));
			itemLabels[i]->SetText("", 3);
			itemLabels[i]->SetRelativePosition(CanvasPos(-1000, -1000));
			continue;
		}

		int col = i % 2;
		int row = i / 2;
		float x = columnX[col];
		float y = (category == 0) ? plantRowY[row] : zombieRowY[row];

		itemButtons[i]->SetRelativePosition(CanvasPos(x, y));
		itemButtons[i]->SetTransprancy(255);
		itemButtons[i]->LoadNormalPicture(entries[i].icon);

		itemLabels[i]->SetRelativePosition(CanvasPos(x, y + 66));
		itemLabels[i]->SetText((i == selected ? "$7" : "$0") + entries[i].name, 3);
	}
}

void AlmanacUI::RefreshDetail()
{
	const std::vector<Entry>& entries = (category == 0) ? plants : zombies;
	if (selected < 0 || selected >= (int)entries.size())return;
	const Entry& entry = entries[selected];

	detailName->SetText("$7" + entry.name, 5);
	detailStats->SetText("$2" + entry.stats, 3);
	detailDesc->SetText("$0" + PadLines(entry.desc, 48), 3);

	detailIcon->LoadSprite(entry.icon);
	detailIcon->Update();//先让 spriteInfo.size 跟上新贴图，再把裁剪区重置为整张图
	Vector2D iconSize = detailIcon->GetSpriteSize();
	detailIcon->SetStartAndEndLoc(Pair(0, 0), Pair((int)iconSize.x, (int)iconSize.y));
}

void AlmanacUI::OnItemClicked(int slot)
{
	const std::vector<Entry>& entries = (category == 0) ? plants : zombies;
	if (slot < 0 || slot >= (int)entries.size())return;
	selected = slot;
	RefreshItems();
	RefreshDetail();
}

void AlmanacUI::OnPlantTabClicked()
{
	ShowCategory(0);
}

void AlmanacUI::OnZombieTabClicked()
{
	ShowCategory(1);
}

void AlmanacUI::OnBackClicked()
{
	GameStatics::OpenLevel("Menu");
}

void AlmanacUI::Update()
{
	UserInterface::Update();
}
