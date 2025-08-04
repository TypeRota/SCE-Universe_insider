#include "umaSCE_Page.h"

short umaSCE_main::umaSCE_ui::umaSCE_page::umaSCE_Page::run()
{
	short nextPage = page::CURRENT;
	while (nextPage == page::CURRENT)
	{
		_ui.cls();
		_ui.reset();
		buildPage();
		_ui.run();

		std::string input = _ui.getUserInput();
		nextPage = handlePageInput(input);
	}
	return nextPage;
}
void umaSCE_main::umaSCE_ui::umaSCE_page::umaSCE_PageManager::setInitialPage(short id)
{
	if (_pages.count(id))
	{
		_currentPage = id;
	}
	else
	{
		// 如果指定的页面不存在，则设置为退出状态
		_currentPage = page::EXIT;
	}
}

void umaSCE_main::umaSCE_ui::umaSCE_page::umaSCE_PageManager::start()
{
	if (_currentPage == page::EXIT)
	{
		return;
	}
	while (_currentPage != page::EXIT)
	{
		auto it = _pages.find(_currentPage);
		if (it == _pages.end())
		{
			break;
		}
		short nextPage = it->second->run();
		_currentPage = nextPage;
 	}
}
