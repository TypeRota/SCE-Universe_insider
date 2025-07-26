#include "umaSCE_UI.h"
#include <iostream>
#include<fmt/core.h>

void umaSCE_main::umaSCE_ui::umaSCE_UI::post(const std::string& textContent, const fmt::v11::rgb& color)
{
	fmt::print(fmt::fg(color), "{}", textContent);
}

bool umaSCE_main::umaSCE_ui::umaSCE_UI::build()
{
	//规则：
	//1.在标题后插入与标题同等长度的--，作为标题的分割线
	//2.列表由a开始，逐级递增
	//3.1 错误提示(color::RED)： ×textContent×
	//3.2 警告提示(color::YELLOW)： !textContent!
	//3.3 消息提示(color::GREEN)： -textContent-
	//3.4 其他提示(其余颜色)： +textContent+
	for(auto it = article.begin(); it!=article.end();)
	{
		try 
		{
			if(it->type == type::TITLE)
			{
				it = article.insert(std::next(it), { type::NEWLINE, "" });
				it = article.insert(std::next(it), {type::TEXT, std::string(it->textContent.size(), '-')});
				++it;
			}
			else if(it->type == type::LIST)
			{
				static char listPrefix = 'a';
				it->textContent = std::string(1, listPrefix++) + ". " + it->textContent;
				it = article.insert(std::next(it), { type::NEWLINE, "" });
				++it;
			}
			else if(it->type == type::HINT)
			{
				if (it->color.r == 255)
				{
					it->textContent = "×" + it->textContent + "×"; //错误提示
					it = article.insert(std::next(it), { type::NEWLINE, "" });
				}
				else if (it->color.r == 255)
				{
					it->textContent = "!" + it->textContent + "!"; //警告提示
					it = article.insert(std::next(it), { type::NEWLINE, "" });
				}
				else if (it->color.r == 83)
	 			{
					it->textContent = "-" + it->textContent + "-"; //消息提示
					it = article.insert(std::next(it), { type::NEWLINE, "" });
				}
				else
				{
					it->textContent = "+" + it->textContent + "+"; //其他提示
					it = article.insert(std::next(it), { type::NEWLINE, "" });
				}
				++it;
			}
			else if(it->type == type::TEXT)
			{
				it = article.insert(it, { type::NEWLINE, "" });
				++it;
			}
			else if(it->type == type::NEWLINE)
			{
				++it;
			}
			else
			{
				it = article.erase(it); //删除未知类型的元素
			}
		}
		catch (const char& err)
		{
			throw("umaSCE_main::umaSCE_ui::build ：未知错误");
		}
	}
	return true;
}

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertTitle(const std::string& textContent, fmt::v11::rgb color)
{
	article.push_back({type::TITLE,textContent,color});
}

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertText(const std::string& textContent, fmt::v11::rgb color)
{
	article.push_back({ type::TEXT, textContent, color });
}

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertHint(const std::string& textContent, fmt::v11::rgb color)
{
	article.push_back({ type::HINT, textContent, color });
}

bool umaSCE_main::umaSCE_ui::umaSCE_UI::run()
{
	if (!build())
	{
		throw("umaSCE_main::umaSCE_ui::run ：构建失败");
	}
	for (const auto& it : article)
	{
		switch (it.type)
		{
		case type::TITLE:
			post(it.textContent,it.color);
			break;
		case type::TEXT:
			post(it.textContent, it.color);
			break;
		case type::HINT:
			post(it.textContent, it.color);
			break;
		case type::LIST:
			post(it.textContent, it.color);
			break;
		case type::NEWLINE:
			std::cout << std::endl;
			break;
		default:
			break;
		}
	}
	return true;
}
