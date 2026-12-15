#pragma once
#include"coreMinimal.h"
//图鉴关卡：只显示 UI，不创建世界对象/控制器，也不切换背景音乐
class AlmanacLevel final : public Level {
public:
	AlmanacLevel() {}
	virtual void BeginPlay() override;
	virtual std::string GetLevelName() const override { return "Almanac"; }
};
