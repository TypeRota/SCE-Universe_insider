#include<iostream>
#include<vector>
#include "umaSCE_Core.h"
#include "umaSCE_Main.h"
#include "umaSCE_Setting.h"

namespace umaColor = umaSCE_main::umaSCE_ui::color;
namespace umaPage = umaSCE_main::umaSCE_ui::umaSCE_page;
namespace umaSet = umaSCE_main::umaSCE_setting;

umaSCE_main::umaSCE_Main uma1;
std::vector<umaSCE_main::umaSCE_Main>compareUma{};
umaSet::umaSCE_SettingManager set1;
umaSCE_main::umaSCE_tools::Resources::Resocers res;
umaSCE_main::umaSCE_tools::Resources::Resocers res;

int main()
{
  #ifdef _WIN32
	//Windows控制台使用UTF-8编码
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
  #endif

	//注册设置项
	umaSet::umaSCE_SettingBuilder setBuilder;
	{
		setBuilder
			.addBool("isShowFriendshipRate", false)
			.addBool("isShowAllFriendshipRate", false)
			.addBool("isShowTrueSpecialtyRate", true)
			.addUnshort("height", 700)
			.addUnshort("width", 520)
			.addBool("isCalcV2", true)
			.addBool("isCalcV3", true)
			.addBool("isCalcV4", true)
			.addBool("isAutoSaveCardData", false)
			.addWstring("cardDataSavePath", GetUserDocumentsFolder())
			.addWstring("cardDataOpenPath", GetUserDocumentsFolder())
			.addWstring("settingDataSavePath", std::wstring(L""))
			.addString("homeTitle", "SCE-UNIVERSE")
			.addUnshort("port", 25821)
			.addBool("isCalcV5", true)
			.addInt("defaultLoopV5", 5000)
			.addBool("isV5rectify",false)
			.addVectorInt("v5DefaultSpeed", { 0,0,0 })
			.addBool("isV5Speedrectify", false)
			.addVectorInt("v5DefaultStamina", { 0,0,0 })
			.addBool("isV5Staminarectify", false)
			.addVectorInt("v5DefaultPower", { 0,0,0 })
			.addBool("isV5Powerrectify", false)
			.addVectorInt("v5DefaultGuts", { 0,0,0 })
			.addBool("isV5Gutsrectify", false)
			.addVectorInt("v5DefaultWit", { 0,0,0 })
			.addBool("isV5Witrectify", false)
			.build(set1);
	}

	//{
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowFriendshipRate", false));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowAllFriendshipRate", false));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isShowTrueSpecialtyRate", true));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("height", 700));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("width", 520));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV2", true));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV3", true));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV4", true));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isAutoSaveCardData", false));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("cardDataSavePath", GetUserDocumentsFolder()));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("cardDataOpenPath", GetUserDocumentsFolder()));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingWstring>("settingDataSavePath", std::wstring(L"")));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingString>("homeTitle", "SCE-UNIVERSE"));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcDI", false));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("port", 25821));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingBool>("isCalcV5", true));
	//	set1.addSetting(std::make_unique<umaSet::umaSCE_SettingUnshort>("defaultLoopV5", 5000));
	//}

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
						manager.addPage(umaPage::page::V5RECTIFY, std::make_unique<umaPage::v5rectify>());
						manager.addPage(umaPage::page::CALCULATE_MAIN, std::make_unique<umaPage::calculate_main>());
						manager.addPage(umaPage::page::CALCULATE_V5, std::make_unique<umaPage::calculate_v5>());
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
				manager.addPage(umaPage::page::FILE, std::make_unique<umaPage::file>());
				manager.addPage(umaPage::page::SYSTEM, std::make_unique<umaPage::system>());
				manager.addPage(umaPage::page::PREVIEW, std::make_unique<umaPage::preview>());
			}
			manager.addPage(umaPage::page::ABOUT, std::make_unique<umaPage::about>());
			{
				manager.addPage(umaPage::page::DESCRIPTION, std::make_unique<umaPage::description>());
				manager.addPage(umaPage::page::CHANGELOG, std::make_unique<umaPage::changelog>());
				manager.addPage(umaPage::page::LICENSE, std::make_unique<umaPage::license>());
				manager.addPage(umaPage::page::CONTRIBUTION, std::make_unique<umaPage::contribution>());
				manager.addPage(umaPage::page::SOURCE, std::make_unique<umaPage::source>());
				manager.addPage(umaPage::page::DEPENDENCY, std::make_unique<umaPage::dependence>());
				manager.addPage(umaPage::page::CONTACT, std::make_unique<umaPage::contact>());
				manager.addPage(umaPage::page::DEVELOPER, std::make_unique<umaPage::develop>());
			}
		}
		//manager.addPage(umaPage::page::ERR, std::make_unique<umaPage::err>());
	}

	//初始化页面
	manager.setInitialPage(umaSCE_main::umaSCE_ui::umaSCE_page::page::V5RECTIFY);

	//启动页面
	manager.start();
}