#pragma once

#include "umaSCE_Page.h"
namespace umaSCE_main::umaSCE_ui::umaSCE_page {
	class license : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("开源许可证");
			_ui.insertHint("本软件基于GNU GPLv3协议开发", color::GRAY);
			_ui.insertNewLine();
			_ui.insertText("SCE-UNIVERSE  Copyright (C) 2025  OracleLoadstar");
            _ui.insertNewLine();
            _ui.insertText("This program comes with ABSOLUTELY NO WARRANTY;");
            _ui.insertNewLine();
            _ui.insertText("This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'.");
            _ui.insertNewLine();
            _ui.insertText("under certain conditions; type `show c' for details.");
			_ui.insertNewLine();
            _ui.insertOption("查看完整协议",1);
            _ui.insertOption("返回", 2);
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input) override
		{
			if(input=="1"){
                return page::LICENSE2;
            }
            else if (input == "2") {
                return  page::ABOUT;
            } else {
                return page::CURRENT;
            }
		}
	};
}
