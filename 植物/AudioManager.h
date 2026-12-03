#pragma once
#include<string>
class AudioManager final
{
public:
	static AudioManager& Get();

	//播 BGM（loop=true 循环）
	void PlayBGM(const std::string& path, bool loop = true);
	void StopBGM();

	//调试用：当前是否真的在播
	bool IsBGMPlaying();

private:
	AudioManager() = default;
	bool bOpened = false;
};