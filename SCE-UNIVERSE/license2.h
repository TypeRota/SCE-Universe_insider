#pragma once

#include "license.h"
#include "umaSCE_Page.h"
namespace umaSCE_main::umaSCE_ui::umaSCE_page {
	class license2 : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("开源许可证");
			_ui.insertHint("请前往这里查看:https://www.gnu.org/licenses/");
			_ui.insertInput(true);
		}
		short handlePageInput(const std::string& input) override
		{
            return page::LICENSE;
		}
	};
}