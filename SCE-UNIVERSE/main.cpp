#include<iostream>
#include "umaSCE_Main.h"
#include "umaSCE_UI.h"
#include<fmt/core.h>
#include <fmt/color.h>
int main()
{
	umaSCE_main::umaSCE_ui::umaSCE_UI ui;
	ui.insertTitle("SCE-UNIVERSE", umaSCE_main::umaSCE_ui::color::YELLOW);
	ui.insertList({ {"Item 1", umaSCE_main::umaSCE_ui::color::RED},{"Item 2", umaSCE_main::umaSCE_ui::color::RED} });
	ui.run();
	system("pause");
} 