#pragma once



#include<unordered_map>
#include<easyx.h>
#include<string>



struct ImageResource {
	IMAGE** images;
	int num;
};
class ResourceManager {
public:
	std::unordered_map<std::string, IMAGE*> imagepool;
	std::unordered_map<std::string, ImageResource>animationPool;
	

	void Load(std::string name, std::string path, int we, int hi);//加载单张图片
	void Load(std::string name, std::string path, int we, int hi, int num);//加载多张动画图片
	void Load(std::string name, std::string path, int we, int hi, int num, int row, int col);//加载动画图片
	//把动画里的一帧拷成新的静态图片放入 imagepool，供 Button/Image 当图标使用
	void LoadFrameFromAnimation(std::string name, std::string animationName, int index = 0);

	void Initialize();
	ResourceManager();
	~ResourceManager();

	IMAGE* Fetch(std::string name);
	ImageResource FetchAnimation(std::string name);


};
