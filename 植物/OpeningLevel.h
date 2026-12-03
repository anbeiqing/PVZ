#pragma once
#include"coreMinimal.h"

class OpeningLevel final : public Level
{
public:
	virtual std::string GetLevelName() const override { return "Opening"; }
	virtual void BeginPlay() override;
	virtual void EndPlay() override;
};
