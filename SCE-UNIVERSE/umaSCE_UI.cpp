#include "umaSCE_UI.h"
#include <iostream>
#include<fmt/core.h>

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
				//插入分割线
				it = article.insert(std::next(it), {type::TEXT, std::string(it->textContent.size(), '-')});
				it->color = it->color; //保持标题颜色
				++it; //跳过分割线
			}
			else if(it->type == type::LIST)
			{
				//列表项前缀
				static char listPrefix = 'a';
				it->textContent = std::string(1, listPrefix++) + ". " + it->textContent; //添加前缀
				it->color = color::DEFAULT; //列表项颜色设为默认颜色
				++it; //移动到下一个元素
			}
			else if(it->type == type::HINT)
			{
				if (it->color == color::RED)
				{
					it->textContent = "×" + it->textContent + "×"; //错误提示
				}
				else if (it->color == color::YELLOW)
				{
					it->textContent = "!" + it->textContent + "!"; //警告提示
				}
				else if (it->color == color::GREEN)
				{
					it->textContent = "-" + it->textContent + "-"; //消息提示
				}
				else
				{
					it->textContent = "+" + it->textContent + "+"; //其他提示
				}
				++it; //移动到下一个元素
			}
			else if(it->type == type::TEXT)
			{
				//文本内容不变
				++it; //移动到下一个元素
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

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertTitle(const std::string& textContent, unsigned short color)
{
	article.push_back({type::TITLE,textContent,color});
}

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertText(const std::string& textContent, unsigned short color)
{
	article.push_back({ type::TEXT, textContent, color });
}

void umaSCE_main::umaSCE_ui::umaSCE_UI::insertHint(const std::string& textContent, unsigned short color)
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
		switch (it.color)
		{
		case color::DEFAULT:
		default:
			break;
		}

		switch (it.type)
		{
		case type::TITLE:
			std::cout << it.textContent << std::endl;
		default:
			break;
		}
	}
	return true;
}
