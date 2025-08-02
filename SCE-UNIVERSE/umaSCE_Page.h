#pragma once
#include <string>
#include <memory>
#include <map>
#include "umaSCE_Main.h"
#include"umaSCE_UI.h"

namespace umaSCE_main::umaSCE_ui::umaSCE_page 
{
namespace page
{
	// 退出应用
	constexpr short EXIT = -1;
	//停留至当前页面
	constexpr short CURRENT = 0;

	//欢迎界面
	constexpr short WELCOME = 1;
	//主界面
	constexpr short MAIN = 2;
	//设置页面
	constexpr short SETTING = 3;
	//关于页面
	constexpr short ABOUT = 4;
	//开始界面
	constexpr short START = 5 ;

	//计算页面
	constexpr short EVALUATE = 6;
	//打开支援卡
	constexpr short OPEN = 7;
	//联机获取支援卡
	constexpr short ONLINE = 8;
	//对比支援卡
	constexpr short COMPARE = 9;

	//显示设置
	constexpr short DISPLAY = 10;
	//计算设置
	constexpr short CALCULATE = 11;
	//文件设置
	constexpr short FILE = 12;
	//系统设置
	constexpr short SYSTEM = 13;
	//预览内容
	constexpr short PREVIEW = 14;
	//开发者设置
	constexpr short DEVELOPER = 15;

	//更新日志
	constexpr short CHANGELOG = 16;
	//开源许可证
	constexpr short LICENSE = 17;
	//开源许可证-引导
	constexpr short LICENSE2 = 25;
	//贡献指南
	constexpr short CONTRIBUTION = 18;
	//源代码
	constexpr short SOURCE = 19;
	//依赖项
	constexpr short DEPENDENCY = 20;
	//联系我们
	constexpr short CONTACT = 21;

	//计算界面
	constexpr short CALCULATE_MAIN = 23;
	//计算结果
	constexpr short RESULT = 24;
}
class umaSCE_Page
{
protected:
	umaSCE_UI _ui;

	virtual void buildPage() = 0;
	virtual short handlePageInput(const std::string& input) = 0;

public:
	virtual ~umaSCE_Page() = default;

	short run();
};
class umaSCE_PageManager {
private:
	std::map<short, std::unique_ptr<umaSCE_Page>> _pages;
	short _currentPage;
public:
	// 构造函数，初始化当前页面为退出状态
	umaSCE_PageManager() : _currentPage(page::EXIT) {}
	//添加页面
	void addPage(short id, std::unique_ptr<umaSCE_Page> page)
	{
		_pages[id] = std::move(page);
	}
	//设定初始化页面
	void setInitialPage(short id);
	//页面循环
	void start();
};
}
