#include<iostream>
#include<vector>
#include "umaSCE_Core.h"

namespace umaColor = umaSCE_main::umaSCE_ui::color;
namespace umaPage = umaSCE_main::umaSCE_ui::umaSCE_page;
namespace umaSet = umaSCE_main::umaSCE_setting;

umaSCE_main::umaSCE_Main uma1;
std::vector<umaSCE_main::umaSCE_Main>compareUma{};
umaSet::umaSCE_SettingManager set1;
umaSCE_main::umaSCE_tools::Resources::Resocers res;

int main()
{
  #ifdef _WIN32
	//Windows控制台使用UTF-8编码
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
  #endif

	//注册设置项
	{
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowFriendshipRate", false));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowAllFriendshipRate", false));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowTrueSpecialtyRate", true));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("height", 700));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("width", 520));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV2", true));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV3", true));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV4", true));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isAutoSaveCardData", false));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("cardDataSavePath", std::wstring(L"")));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("cardDataopenPath", std::wstring(L"")));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("settingDataSavePath", std::wstring(L"")));
		set1.addSetting(std::make_unique<umaSet::umaSCE_SettingString>("homeTitle", "SCE-UNIVERSE"));
	}
	//修改控制台大小
	// setWindowSize(set1.getSetting<unsigned short>("height"), set1.getSetting<unsigned short>("width"));

	//加载模型
	umaSCE_main::umaSCE_tools::model::model mo;
	mo.check_model("../model.model");

	//页面路由类
	umaSCE_main::umaSCE_ui::umaSCE_page::umaSCE_PageManager manager;
	//注册页面
	{
		manager.addPage(umaPage::page::WELCOME, std::make_unique<umaPage::welcome>());
		manager.addPage(umaPage::page::MAIN, std::make_unique<umaPage::main>());
		{
			manager.addPage(umaPage::page::START, std::make_unique<umaPage::start>());
			{
				manager.addPage(umaPage::page::OPEN, std::make_unique<umaPage::open>());
				{
					manager.addPage(umaPage::page::EVALUATE, std::make_unique<umaPage::evaluate>());
					{
						manager.addPage(umaPage::page::CALCULATE_MAIN, std::make_unique<umaPage::calculate_main>());
						{
							manager.addPage(umaPage::page::RESULT, std::make_unique<umaPage::reselt>());
						}
					}
				}
			manager.addPage(umaPage::page::ONLINE, std::make_unique<umaPage::online>());
			manager.addPage(umaPage::page::COMPARE, std::make_unique<umaPage::compare>());
			}
			manager.addPage(umaPage::page::SETTING, std::make_unique<umaPage::setting>());
			{
				manager.addPage(umaPage::page::DISPLAY, std::make_unique<umaPage::display>());
				manager.addPage(umaPage::page::CALCULATE, std::make_unique<umaPage::calculate>());
			}
			manager.addPage(umaPage::page::ABOUT, std::make_unique<umaPage::about>());
			{
				manager.addPage(umaPage::page::DESCRIPTION, std::make_unique<umaPage::description>());
				manager.addPage(umaPage::page::LICENSE, std::make_unique<umaPage::license>());
				manager.addPage(umaPage::page::CONTRIBUTION, std::make_unique<umaPage::contribution>());
				manager.addPage(umaPage::page::SOURCE, std::make_unique<umaPage::source>());
				manager.addPage(umaPage::page::DEPENDENCY, std::make_unique<umaPage::dependence>());
				manager.addPage(umaPage::page::CONTACT, std::make_unique<umaPage::contact>());
			}
		}
	}
	//初始化页面
	manager.setInitialPage(umaSCE_main::umaSCE_ui::umaSCE_page::page::WELCOME);
	//启动页面
	manager.start();
}