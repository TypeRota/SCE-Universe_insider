#pragma once
#include"umaSCE_Main.h"
#include <string>
#include<list>

namespace umaSCE_main::umaSCE_ui {
namespace color {
	constexpr unsigned short DEFAULT = 0;
	constexpr unsigned short RED = 1;
	constexpr unsigned short GREEN = 2;
	constexpr unsigned short BLUE = 3;
	constexpr unsigned short YELLOW = 4;
	constexpr unsigned short PURPLE = 5;
	constexpr unsigned short CYAN = 6;
	constexpr unsigned short GRAY = 7;
}
namespace type
{
	constexpr unsigned short TEXT = 0;
	constexpr unsigned short HINT = 1;
	constexpr unsigned short TITLE = 2;
	constexpr unsigned short LIST = 3;
}
class umaSCE_UI
{
private:
	struct Tiles
	{
		/*
		* 0-文本
		* 1-提示
		* 2-标题
		* 3-链表
		*/
		unsigned short type = 0;
		std::string textContent = "";
		/*
		* 0-无颜色
		* 1-红色
		* 2-绿色
		* 3-蓝色
		* 4-黄色
		* 5-紫色
		* 6-青色
		* 7-灰色
		*/
		unsigned short color = 0;
	};
	std::list<Tiles> article{};
	bool build();
public:
	struct ListItem
	{
		std::string textContent = "";
		unsigned short color = 0;
	};

	void insertTitle(const std::string& textContent, unsigned short color = 0);
	void insertText(const std::string& textContent, unsigned short color = 0);
	void insertHint(const std::string& textContent, unsigned short color = 0);

	template<typename...args>
	//{std::string textContent, unsigned short color}
	void insertList(args&&...arg);

	bool run();
};
template<typename ...args>
//ui.insertList(umaSCE_ui::ListItem{"Hello",umaSCE_ui::color::RED},umaSCE_ui::ListItem{"Umamusume",umaSCE_ui::color::DEFAULT});
void umaSCE_UI::insertList(args && ...arg)
{
	(article.push_back({ type::LIST, args.textContent, args.color }), ...);
}
}

