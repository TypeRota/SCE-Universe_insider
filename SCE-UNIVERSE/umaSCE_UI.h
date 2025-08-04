#pragma once
#include <cstdlib>
#include <string>
#include<list>
#include <fmt/color.h>

namespace umaSCE_main::umaSCE_ui {
namespace color 
{
	constexpr fmt::rgb DEFAULT = fmt::rgb(253, 254, 255);
	constexpr fmt::rgb RED = fmt::rgb(255, 107, 107);
	constexpr fmt::rgb GREEN = fmt::rgb(83, 199, 26);
	constexpr fmt::rgb BLUE = fmt::rgb(0,228,255);
	constexpr fmt::rgb YELLOW = fmt::rgb(250, 173, 20);
	constexpr fmt::rgb GRAY = fmt::rgb(127, 132, 138);
	constexpr fmt::rgb PURPLE = fmt::rgb(180, 70, 255);
	constexpr fmt::rgb PINK = fmt::rgb(255, 110, 200);
}
namespace type
{
	constexpr unsigned short TEXT = 0;
	constexpr unsigned short HINT = 1;
	constexpr unsigned short TITLE = 2;
	constexpr unsigned short LIST = 3;
	constexpr unsigned short NEWLINE = 4;
	constexpr unsigned short OPTION = 5;
	constexpr unsigned short INPUT = 6;
	constexpr unsigned short SPAN = 7;
	constexpr unsigned short OPTION_WITHOUT_NEWLINE = 8;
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
		* 4-换行
		* 5-选项
		* 6-输入框
		* 7-Span
		* 8-无换行选项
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
		fmt::v11::rgb color = color::DEFAULT;
	};
	std::list<Tiles> article{};
	bool isBuild = false;
	char listPrefix = 'a';
	unsigned int buildLine = 0;
	void post(const std::string& textContent, const fmt::v11::rgb& color);
	bool build();
public:
	struct ListItem
	{
		std::string textContent ;
		fmt::rgb color;
	};

	void insertTitle(const std::string& textContent, fmt::rgb color = color::YELLOW);
	void insertText(const std::string& textContent, fmt::rgb color = color::DEFAULT);
	void insertSpan(const std::string& textContent, fmt::rgb color = color::DEFAULT);
	void insertHint(const std::string& textContent, fmt::rgb color = color::GREEN);
	void insertInput(const bool& isPause = false, fmt::rgb color = color::YELLOW);
	void insertNewLine();
	void insertOption(const std::string& textContent, const short& index, fmt::rgb color = color::DEFAULT);
	void insertOptionWithoutNewLine(const std::string& textContent, const short& index, fmt::rgb color = color::DEFAULT);
	template<typename...args>
	void insertList(std::initializer_list<ListItem> items) {
		for (const auto& item : items) {
			article.push_back(Tiles{ type::LIST, item.textContent, item.color });
		}
	}
	void display(const std::string& textContent, bool isNewLine = false, fmt::rgb color = color::DEFAULT);
	void reset() noexcept
	{
		article.clear();
		isBuild = false;
		listPrefix = 'a';
		buildLine = 0;
	}
	void erase(unsigned int& line);
	void erase(unsigned int& startLine, unsigned int& endLine);
	void resetList() noexcept;
	void cls() noexcept
	{
		#ifdef _WIN32
		system("cls");
		#else
		system("clear");
		#endif

	}
	std::string getUserInput();
	bool run();
};
}

