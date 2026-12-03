#include"AudioManager.h"
#include<windows.h>
#pragma comment(lib, "winmm.lib")

//MCI 的别名，固定一个就够（同时只播一条）
static const char* kBgmAlias = "dsh_bgm";

AudioManager& AudioManager::Get()
{
	static AudioManager instance;
	return instance;
}

void AudioManager::PlayBGM(const std::string& path, bool loop)
{
	StopBGM();

	//MCI 是 ANSI 接口，工程目录带中文（植物）时直接传 GBK 路径可能 open 失败，
	//先转成 8.3 短路径（纯 ASCII）最稳
	std::string realPath = path;
	char shortPath[MAX_PATH] = { 0 };
	if (GetShortPathNameA(path.c_str(), shortPath, MAX_PATH) > 0)realPath = shortPath;

	std::string open = "open \"" + realPath + "\" type mpegvideo alias ";
	open += kBgmAlias;
	if (mciSendStringA(open.c_str(), nullptr, 0, nullptr) != 0)return;   //打不开就算了，不弹框
	bOpened = true;

	std::string play = "play ";
	play += kBgmAlias;
	if (loop)play += " repeat";      //从开头播到结尾就一直循环
	mciSendStringA(play.c_str(), nullptr, 0, nullptr);
}

void AudioManager::StopBGM()
{
	if (!bOpened)return;
	std::string stop = "stop ";  stop += kBgmAlias;
	mciSendStringA(stop.c_str(), nullptr, 0, nullptr);
	std::string close = "close "; close += kBgmAlias;
	mciSendStringA(close.c_str(), nullptr, 0, nullptr);
	bOpened = false;
}

bool AudioManager::IsBGMPlaying()
{
	char buf[64] = { 0 };
	std::string status = "status "; status += kBgmAlias; status += " mode";
	if (mciSendStringA(status.c_str(), buf, sizeof(buf), nullptr) != 0)return false;
	return std::string(buf) == "playing";
}