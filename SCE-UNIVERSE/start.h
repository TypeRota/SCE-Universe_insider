#pragma once
#include <vector>
#include "umaSCE_Core.h"
#include "selector_for_linux.h"#include <climits>

extern umaSCE_main::umaSCE_Main uma1;
extern std::vector<umaSCE_main::umaSCE_Main> compareUma;
extern umaSCE_main::umaSCE_setting::umaSCE_SettingManager set1;
extern umaSCE_main::umaSCE_tools::Resources::Resocers res;

namespace umaSCE_main::umaSCE_ui::umaSCE_page
{
	umaSCE_edu::umaSCE_EDU::EPT v5ex;
	umaSCE_edu::umaSCE_EDU::EPT v5highest;
	umaSCE_edu::umaSCE_EDU::EPT v5lowest;
	int v5recMain = 0, v5recFold = 0, v5recSP = 0;

	class start : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(主界面) 开始");
			_ui.insertOption("创建新的支援卡", 1);
			_ui.insertOption("打开保存的支援卡", 2);
			_ui.insertOption("联机获取支援卡", 3);
			_ui.insertOption("对比支援卡", 4);
			_ui.insertOption("返回", 0);

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input) override
		{
			if (input == "1")
			{
				uma1.destory();
				return page::EVALUATE;
			}
			else if (input == "2")
			{
				return page::OPEN;
			}
			else if (input == "3")
			{
				return page::ONLINE;
			}
			else if (input == "4")
			{
				return page::COMPARE;
			}
			else if (input == "0")
			{
				return page::MAIN;
			}
			else
			{
				return page::CURRENT; // 保持在当前页面
			}
		}
	};

	//开始的子页面
	class evaluate : public umaSCE_Page
	{
	private:
		bool isUnique = false;
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(开始) " + uma1.pushName() + "预设");
			if (isUnique) _ui.insertOption("切换至基础属性", 200, color::GRAY); else _ui.insertOption("切换至固有属性", 200, color::GRAY);
			_ui.insertOptionWithoutNewLine("类型: ", 100);
			switch (uma1.pushType())
			{
			case 0:
				_ui.insertText("速度", color::BLUE);
				break;
			case 1:
				_ui.insertText("耐力", color::RED);
				break;
			case 2:
				_ui.insertText("力量", color::YELLOW);
				break;
			case 3:
				_ui.insertText("根性", color::PINK);
				break;
			case 4:
				_ui.insertText("智力", color::GREEN);
				break;
			default:
				_ui.insertText("未知", color::GRAY);
				break;
			}
			_ui.insertNewLine();
			if (!isUnique)
			{
				_ui.insertOptionWithoutNewLine("友情加成: ", 101);
				_ui.insertText(std::to_string(uma1.pushRate("friendshipBonus")));
				_ui.insertOptionWithoutNewLine("训练加成: ", 102);
				_ui.insertText(std::to_string(uma1.pushRate("traningEffect")));
				_ui.insertOptionWithoutNewLine("干劲加成: ", 103);
				_ui.insertText(std::to_string(uma1.pushRate("moodEffect")));
				if (set1.getSetting<bool>("isShowFriendshipRate"))
				{
					uma1.evalV2();
					_ui.insertHint("友情训练倍率 { " + std::to_string(uma1.pushEpt("friendshipRate")) + " }", color::GRAY);
					_ui.insertNewLine();
				}
				_ui.insertOptionWithoutNewLine("得 意 率: ", 104);
				_ui.insertText(std::to_string(uma1.pushRate("specialtyPriority")));
				if (set1.getSetting<bool>("isShowTrueSpecialtyRate"))
				{
					uma1.evalV3();
					_ui.insertHint("{ " +
						std::to_string(uma1.pushEpt("specialtyRate")) + " " +
						std::to_string(uma1.pushEpt("unspecialtyRate") * 4) + " " +
						std::to_string(uma1.pushEpt("nonTrainingRate")) + " }",color::GRAY);
					_ui.insertNewLine();
				}
				_ui.insertOptionWithoutNewLine("初期羁绊: ", 105);
				_ui.insertText(std::to_string(uma1.pushRate("initalFriendship")));
			}
			else
			{
				_ui.insertOptionWithoutNewLine("友情加成: ", 101);
				_ui.insertText(std::to_string(uma1.pushUnique("friendshipBonus")));
				_ui.insertNewLine();
				_ui.insertOptionWithoutNewLine("训练加成: ", 102);
				_ui.insertText(std::to_string(uma1.pushUnique("traningEffect")));
				_ui.insertOptionWithoutNewLine("干劲加成: ", 103);
				_ui.insertText(std::to_string(uma1.pushUnique("moodEffect")));
				if (set1.getSetting<bool>("isShowFriendshipRate"))
				{
					uma1.evalV2();
					_ui.insertHint("友情训练倍率 { " + std::to_string(uma1.pushEpt("friendshipRate")) + " }", color::GRAY);
					_ui.insertNewLine();
				}
				_ui.insertOptionWithoutNewLine("得 意 率: ", 104);
				_ui.insertText(std::to_string(uma1.pushUnique("specialtyPriority")));
				if (set1.getSetting<bool>("isShowTrueSpecialtyRate"))
				{
					uma1.evalV3();
					_ui.insertHint("{ " +
						std::to_string(uma1.pushEpt("specialtyRate")) + " " +
						std::to_string(uma1.pushEpt("unspecialtyRate") * 4) + " " +
						std::to_string(uma1.pushEpt("nonTrainingRate")) + " }", color::GRAY);
					_ui.insertNewLine();
				}
				_ui.insertOptionWithoutNewLine("初期羁绊: ", 105);
				_ui.insertText(std::to_string(uma1.pushUnique("initalFriendship")));
			}
			_ui.insertNewLine();
			_ui.insertOptionWithoutNewLine("速度加成: ", 111);
			_ui.insertText(std::to_string(uma1.pushBonus("speed")));
			_ui.insertOptionWithoutNewLine("耐力加成: ", 112);
			_ui.insertText(std::to_string(uma1.pushBonus("stamina")));
			_ui.insertOptionWithoutNewLine("力量加成: ", 113);
			_ui.insertText(std::to_string(uma1.pushBonus("power")));
			_ui.insertOptionWithoutNewLine("根性加成: ", 114);
			_ui.insertText(std::to_string(uma1.pushBonus("guts")));
			_ui.insertOptionWithoutNewLine("智力加成: ", 115);
			_ui.insertText(std::to_string(uma1.pushBonus("wit")));
			_ui.insertOptionWithoutNewLine("S P 加成: ", 116);
			_ui.insertText(std::to_string(uma1.pushBonus("sp")));
			if (set1.getSetting<bool>("isShowAllFriendshipRate"))
			{
				_ui.insertHint("总友情加成 { " + std::to_string(uma1.pushEpt("allFriendshipRate")) + " }",color::GRAY);
			}
			_ui.insertNewLine();

			_ui.insertOption("修改支援卡名称",1);
			_ui.insertOption("清空预设", 2);
			_ui.insertOption("开始评估", 3,color::GREEN);

			if (set1.getSetting<bool>("isCalcV5"))
			{
				_ui.insertNewLine();
				_ui.insertOptionWithoutNewLine("循环次数: { ", 4, color::GRAY);
				_ui.insertSpan(std::to_string(set1.getSetting<int>("defaultLoopV5")), color::GRAY);
				_ui.insertText(" }", color::GRAY);
			}

			_ui.insertNewLine();
			_ui.insertOption("返回", 0);

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input) override
		{
			if (input == "200")
			{
				isUnique = !isUnique;
				return page::CURRENT;
			}
			else if (input == "100")
			{
				std::string inp = displayEditInfo("类型", uma1.pushType());
				uma1.getType(toNum(inp));
				return page::CURRENT;
			}
			else if (input == "101")
			{
				if (isUnique)
				{
					std::string inp = displayEditInfo("友情加成", uma1.pushUnique("friendshipBonus"));
					uma1.getUnique("friendshipBonus", toNum(inp));
				}
				else
				{
					std::string inp = displayEditInfo("友情加成", uma1.pushRate("friendshipBonus"));
					uma1.getRate("friendshipBonus", toNum(inp));
				}
				return page::CURRENT;
			}
			else if (input == "102") 
			{
				if (isUnique)
				{
					std::string inp = displayEditInfo("训练加成", uma1.pushUnique("traningEffect"));
					uma1.getUnique("traningEffect", toNum(inp));
				}
				else
				{
					std::string inp = displayEditInfo("训练加成", uma1.pushRate("traningEffect"));
					uma1.getRate("traningEffect", toNum(inp));
				}
				return page::CURRENT;
			}
			else if (input == "103")
			{
				if (isUnique)
				{
					std::string inp = displayEditInfo("干劲加成", uma1.pushUnique("moodEffect"));
					uma1.getUnique("moodEffect", toNum(inp));
				}
				else
				{
					std::string inp = displayEditInfo("干劲加成", uma1.pushRate("moodEffect"));
					uma1.getRate("moodEffect", toNum(inp));
				}
				return page::CURRENT;
			}
			else if (input == "104")
			{
				if (isUnique)
				{
					std::string inp = displayEditInfo("得意率", uma1.pushUnique("specialtyPriority"));
					uma1.getUnique("specialtyPriority", toNum(inp));
				}
				else
				{
					std::string inp = displayEditInfo("得意率", uma1.pushRate("specialtyPriority"));
					uma1.getRate("specialtyPriority", toNum(inp));
				}
				return page::CURRENT;
			}
			else if (input == "105")
			{
				if (isUnique)
				{
					std::string inp = displayEditInfo("初期羁绊", uma1.pushUnique("initalFriendship"));
					uma1.getUnique("initalFriendship", toNum(inp));
				}
				else
				{
					std::string inp = displayEditInfo("初期羁绊", uma1.pushRate("initalFriendship"));
					uma1.getRate("initalFriendship", toNum(inp));
				}
				return page::CURRENT;
			}
			else if (input == "111")
			{
				std::string inp = displayEditInfo("速度加成", uma1.pushBonus("speed"));
				uma1.getBonus("speed", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "112")
			{
				std::string inp = displayEditInfo("耐力加成", uma1.pushBonus("stamina"));
				uma1.getBonus("stamina", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "113")
			{
				std::string inp = displayEditInfo("力量加成", uma1.pushBonus("power"));
				uma1.getBonus("power", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "114")
			{
				std::string inp = displayEditInfo("根性加成", uma1.pushBonus("guts"));
				uma1.getBonus("guts", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "115")
			{
				std::string inp = displayEditInfo("智力加成", uma1.pushBonus("wit"));
				uma1.getBonus("wit", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "116")
			{
				std::string inp = displayEditInfo("S P 加成", uma1.pushBonus("sp"));
				uma1.getBonus("sp", toNum(inp));
				return page::CURRENT;
			}
			else if (input == "1")
			{
				std::string name = displayEditInfo("名称",uma1.pushName());
				uma1.getName(name);
				return page::CURRENT;
			}
			else if (input == "2")
			{
				uma1.destory();
				return page::CURRENT;
			}
			else if (input == "3")
			{
				uma1.evalV1();
				if (!set1.getSetting<bool>("isCalcV5") || set1.getSetting<bool>("isV5rectify"))
				{
					return page::CALCULATE_MAIN;
				}
				if (set1.getSetting<bool>("isCalcV5") && !set1.getSetting<bool>("isV5rectify"))
				{
					return page::V5RECTIFY;
				}
				return page::ERR;
			}
			else if (input == "4")
			{
				set1.setSetting<int>("defaultLoopV5", toInt(displayEditInfo("循环次数", set1.getSetting<int>("defaultLoopV5"))));
				return page::CURRENT;
			}
			else if (input == "0")
			{
				return page::START;
			}
			else
			{
				return page::CURRENT; // 保持在当前页面
			}
		}
	};
	class open : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(开始) 打开支援卡");
			_ui.insertOption("选择支援卡文件", 1);
			_ui.insertOption("返回", 0);

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input)
		{
			if (input == "1")
			{
				umaSCE_main::umaSCE_tools::Resources::Resocers res;
				bool filechoose = res.read(uma1);
				if (filechoose) 
				{
					res.read(uma1);
					return page::EVALUATE;
				}
				else
				{
					_ui.display("未选择文件或选择了无效的文件。", true, color::RED);
					_ui.display("按下回车键返回...",true ,color::GRAY);
					_ui.getUserInput();
					return page::CURRENT;
				}
			}
			else
			{
				return page::START;
			}
		}
	};
	class online : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(开始) 联网搜索");
			_ui.insertNewLine();

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input) override
		{
			return page::START;
		}
	};
	class compare : public umaSCE_Page
	{
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(开始) 支援卡对比");
			if (compareUma.size() != 0)
			{
				for (auto it : compareUma) 
				{
					switch (it.pushType())
					{
					case 0:
						_ui.insertList({ {it.pushName(),color::BLUE} });
						break;
					case 1:
						_ui.insertList({ {it.pushName(),color::RED} });
						break;
					case 2:
						_ui.insertList({ {it.pushName(),color::YELLOW} });
						break;
					case 3:
						_ui.insertList({ {it.pushName(),color::PINK} });
						break;
					case 4:
						_ui.insertList({ {it.pushName(),color::GREEN} });
						break;
					default:
						_ui.insertList({ {it.pushName(),color::GRAY} });
						break;
					}
				}
			}
			else
			{
				_ui.insertText("当前没有可对比的支援卡。", color::GRAY);
			}
			_ui.insertNewLine();
			_ui.insertOption("添加支援卡", 1);
			_ui.insertOption("移除指定支援卡", 2);
			_ui.insertOption("清空对比列表", 3);
			_ui.insertOption("转到新建预设", 4);
			_ui.insertOption("返回", 0);

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input)
		{
			if (input == "1")
			{
				// umaSCE_main::umaSCE_tools::Resources::Resocers res;
				// bool filechoose = res.read(uma1);
				bool filechoose = false;
				if (filechoose) 
				{
					//后续使用接口对接
					return page::CURRENT;
				}
				else
				{
					_ui.display("未选择文件或选择了无效的文件。", true, color::RED);
					_ui.display("按下回车键返回...", true, color::GRAY);
					_ui.getUserInput();
					return page::CURRENT;
				}
			}
			else if (input == "2")
			{
				//后续使用接口对接
				return page::CURRENT;
			}
			else if (input == "3")
			{
				compareUma.clear();
				return page::CURRENT;
			}
			else if (input == "4")
			{
				uma1.destory();
				return page::EVALUATE;
			}
			else if (input == "0")
			{
				return page::START;
			}
			else
			{
				return page::CURRENT; // 保持在当前页面
			}
		}
	};

	//v5校正界面
	class v5rectify :public umaSCE_Page
	{
	private:
		int rectifyNum = 100000;
	protected:
		void buildPage() override
		{
			_ui.insertTitle("(V5) 校正");
			set1.getSetting<bool>("isV5rectify") ?
				_ui.insertHint("当前状态: { 已校正 }", color::GREEN) : _ui.insertHint("当前状态: { 未校正 }", color::RED);
			
			_ui.insertNewLine();
			_ui.insertOption("速度", 100);
			_ui.insertText("{ " + std::to_string(set1.getSetting<vector<int>>("v5DefaultSpeed")[0]) + "(主) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultSpeed")[1]) + "(副) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultSpeed")[2]) + "(SP) }");

			_ui.insertNewLine();
			_ui.insertOption("耐力", 101);
			_ui.insertText("{ " + std::to_string(set1.getSetting<vector<int>>("v5DefaultStamina")[0]) + "(主) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultStamina")[1]) + "(副) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultStamina")[2]) + "(SP) }");

			_ui.insertNewLine();
			_ui.insertOption("力量", 102);
			_ui.insertText("{ " + std::to_string(set1.getSetting<vector<int>>("v5DefaultPower")[0]) + "(主) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultPower")[1]) + "(副) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultPower")[2]) + "(SP) }");

			_ui.insertNewLine();
			_ui.insertOption("根性", 103);
			_ui.insertText("{ " + std::to_string(set1.getSetting<vector<int>>("v5DefaultGuts")[0]) + "(主) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultGuts")[1]) + "(副) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultGuts")[2]) + "(SP) }");

			_ui.insertNewLine();
			_ui.insertOption("智力", 104);
			_ui.insertText("{ " + std::to_string(set1.getSetting<vector<int>>("v5DefaultWit")[0]) + "(主) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultWit")[1]) + "(副) " +
				std::to_string(set1.getSetting<vector<int>>("v5DefaultWit")[2]) + "(SP) }");

			_ui.insertNewLine();
			_ui.insertOption("校正全部", 1);
			_ui.insertOptionWithoutNewLine("校正次数 : { ", 2);
			_ui.insertText(std::to_string(rectifyNum) + " }");

			_ui.insertNewLine();
			_ui.insertOption("返回", 0);

			_ui.insertInput();

		}
		short handlePageInput(const string& input) override
		{
			umaSCE_Main uma0;
			uma0.getAttributes(
				{ "",0 },
				{ 0,0,0,0,0 },
				{ 0,0,0,0,0 },
				{ 0,0,0,0,0,0 }
			);
			if (input == "100")
			{
				uma0.getType(0);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultSpeed", { ept.v5main,ept.v5fold,ept.v5sp });
			}
			else if (input == "101")
			{
				uma0.getType(1);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultStamina", { ept.v5main,ept.v5fold,ept.v5sp });
			}
			else if (input == "102")
			{
				uma0.getType(2);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultPower", { ept.v5main,ept.v5fold,ept.v5sp });
			}
			else if (input == "103")
			{
				uma0.getType(3);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultGuts", { ept.v5main,ept.v5fold,ept.v5sp });
			}
			else if (input == "104")
			{
				uma0.getType(4);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultWit", { ept.v5main,ept.v5fold,ept.v5sp });
			}
			else if (input == "1")
			{
				uma0.getType(0);
				umaSCE_edu::umaSCE_EDU edu;
				edu.run(uma0, rectifyNum);
				auto ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultSpeed", { ept.v5main,ept.v5fold,ept.v5sp });
				set1.setSetting<bool>("isV5Speedrectify",true);

				uma0.getType(1);
				edu.run(uma0, rectifyNum);
				ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultStamina", { ept.v5main,ept.v5fold,ept.v5sp });
				set1.setSetting<bool>("isV5Staminarectify", true);

				uma0.getType(2);
				edu.run(uma0, rectifyNum);
				ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultPower", { ept.v5main,ept.v5fold,ept.v5sp });
				set1.setSetting<bool>("isV5Powerrectify", true);

				uma0.getType(3);
				edu.run(uma0, rectifyNum);
				ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultGuts", { ept.v5main,ept.v5fold,ept.v5sp });
				set1.setSetting<bool>("isV5Gutsrectify", true);

				uma0.getType(4);
				edu.run(uma0, rectifyNum);
				ept = edu.pushExEpt();
				set1.setSetting<std::vector<int>>("v5DefaultWit", { ept.v5main,ept.v5fold,ept.v5sp });
				set1.setSetting<bool>("isV5Witrectify", true);
			}
			else if (input == "2")
			{
				rectifyNum = toInt(displayEditInfo("校正次数", rectifyNum));
			}
			else if (input == "0")
			{
				return page::CALCULATE;
			}

			if (set1.getSetting<bool>("isV5Speedrectify"))
			{
				if (set1.getSetting<bool>("isV5Staminarectify"))
				{
					if (set1.getSetting<bool>("isV5Powerrectify"))
					{
						if (set1.getSetting<bool>("isV5Gutsrectify"))
						{
							if (set1.getSetting<bool>("isV5Witrectify"))
							{
								set1.setSetting<bool>("isV5rectify", true);
							}
						}
					}
				}
			}
			return page::CURRENT;
		}
	};

	//评估子页面
	class calculate_main : public umaSCE_Page
	{
	private:
		bool isPass = false;
	protected:
		void buildPage() override
		{
			isPass = false;
			_ui.insertTitle("评估中...");
			_ui.insertHint("正在检验数值...", color::GRAY);
			if (!uma1.checked())
			{
				_ui.insertHint("数值检验未通过，请检查支援卡属性。", color::RED);
				_ui.insertInput(true);
				return;
			}
			_ui.insertHint("检验成功！");
			if (set1.getSetting<bool>("isCalcV2"))
			{
				_ui.insertHint("正在计算V2评分...", color::GRAY);
				if (!uma1.evalV2())
				{
					_ui.insertHint("计算失败，请检查支援卡属性。", color::RED);
					_ui.insertInput(true);
					return;
				}
				_ui.insertHint("计算成功！");
			}
			if (set1.getSetting<bool>("isCalcV3"))
			{
				_ui.insertHint("正在计算V3评分...", color::GRAY);
				if (!uma1.evalV3())
				{
					_ui.insertHint("计算失败，请检查支援卡属性。", color::RED);
					_ui.insertInput(true);
					return;
				}
				_ui.insertHint("计算成功！");
			}
			if (set1.getSetting<bool>("isCalcV4"))
			{
				_ui.insertHint("正在计算V4评分...", color::GRAY);
				if (!uma1.evalV4())
				{
					_ui.insertHint("计算失败，请检查支援卡属性。", color::RED);
					_ui.insertInput(true);
					return;
				}
				_ui.insertHint("计算成功！");
			}

			_ui.insertNewLine();
			_ui.insertInput(true);
		}
		short handlePageInput(const std::string& input) override
		{
			if (!isPass)
			{
				return page::CALCULATE_V5;
			}
			else
			{
				return page::RESULT;
			}
		}
	};
	class calculate_v5 :public umaSCE_Page
	{
	private:
		bool isPass = false;
	protected:
		void buildPage() override
		{
			if (set1.getSetting<bool>("isCalcV5"))
			{
				_ui.display("评估中...",true,color::YELLOW);
				_ui.display("------------", true, color::DEFAULT);
				_ui.display("+ 正在计算V5... +", true, color::GRAY);
				umaSCE_edu::umaSCE_EDU edu;
				if (!edu.run(uma1, set1.getSetting<int>("defaultLoopV5")))
				{
					_ui.insertHint("计算失败，这是什么鬼错误。", color::RED);
					_ui.insertInput(true);
					return;
				}
				v5ex = edu.pushExEpt();
				v5highest = edu.pushHighestEpt();
				v5lowest = edu.pushLowestEpt();
				
				_ui.insertNewLine();
				_ui.insertHint("V5计算成功！");
			}
			isPass = true;

			_ui.insertNewLine();
			_ui.insertHint("计算完成！");

			if (set1.getSetting<bool>("isAutoSaveCardData"))
			{
				//保存文件
				res.write(uma1,set1.getSetting<std::wstring>("cardDataSavePath"));
				_ui.insertNewLine();
				_ui.insertHint("支援卡保存成功！");
			}

			_ui.insertNewLine();
			_ui.insertInput(true);
		}
		short handlePageInput(const string& input) override
		{
			if (!isPass)
			{
				return page::EVALUATE;
			}
			else
			{
				return page::RESULT;
			}
		}
	};
	class reselt : public umaSCE_Page
	{
		protected:
		void buildPage() override
		{
			_ui.insertTitle("(预设) " + uma1.pushName());
			_ui.insertSpan("类型: ");
			switch (uma1.pushType())
			{
			case 0:
				_ui.insertText("速度");
				break;
			case 1:
				_ui.insertText("耐力");
				break;
			case 2:
				_ui.insertText("力量");
				break;
			case 3:
				_ui.insertText("根性");
				break;
			case 4:
				_ui.insertText("智力");
				break;
			default:
				_ui.insertText("未知");
				break;
			}

			_ui.insertNewLine();
			_ui.insertSpan("友情加成: ( ");
			_ui.insertText(std::to_string(uma1.pushRate("friendshipBonus")) + " + " + std::to_string(uma1.pushUnique("friendshipBonus")) + " )");
			_ui.insertSpan("训练加成: ( ");
			_ui.insertText(std::to_string(uma1.pushRate("traningEffect")) + " + " + std::to_string(uma1.pushUnique("traningEffect")) + " )");
			_ui.insertSpan("干劲加成: ( ");
			_ui.insertText(std::to_string(uma1.pushRate("moodEffect")) + " + " + std::to_string(uma1.pushUnique("moodEffect")) + " )");
			_ui.insertSpan("得 意 率: ( ");
			_ui.insertText(std::to_string(uma1.pushRate("specialtyPriority")) + " + " + std::to_string(uma1.pushUnique("specialtyPriority")) + " )");
			_ui.insertSpan("初期羁绊: ( ");
			_ui.insertText(std::to_string(uma1.pushRate("initalFriendship")) + " + " + std::to_string(uma1.pushUnique("initalFriendship")) + " )");

			_ui.insertNewLine();
			_ui.insertSpan("属性加成: { ");
			_ui.insertSpan(std::to_string(uma1.pushBonus("speed")) + " ", color::BLUE);
			_ui.insertSpan(std::to_string(uma1.pushBonus("stamina")) + " ", color::RED);
			_ui.insertSpan(std::to_string(uma1.pushBonus("power")) + " ", color::YELLOW);
			_ui.insertSpan(std::to_string(uma1.pushBonus("guts")) + " ", color::PINK);
			_ui.insertSpan(std::to_string(uma1.pushBonus("wit")) + " ", color::GREEN);
			_ui.insertSpan(std::to_string(uma1.pushBonus("sp")) + " ", color::DEFAULT);
			_ui.insertText("}");

			if (set1.getSetting<bool>("isCalcV2"))
			{
				_ui.insertNewLine();
				_ui.insertSpan("友情训练倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("friendshipRate")));
				_ui.insertSpan("总友情训练倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("allFriendshipRate")));
				_ui.insertSpan("友情训练SP获取倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("specialtySpRate")));
				_ui.insertSpan("逛街训练倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("nonSpecialtyRate")));
				_ui.insertSpan("总逛街训练倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("allNonSpecialtyRate")));
				_ui.insertSpan("逛街SP获取倍率: ");
				_ui.insertText(std::to_string(uma1.pushEpt("nonSpecialtySpRate")));
			}

			_ui.insertNewLine();
			_ui.insertSpan("真实得意训练率: { ");
			_ui.insertSpan(std::to_string(uma1.pushEpt("specialtyRate")) + " ", color::GREEN);
			_ui.insertSpan(std::to_string(uma1.pushEpt("unspecialtyRate") * 4.0f) + " ", color::YELLOW);
			_ui.insertSpan(std::to_string(uma1.pushEpt("nonTrainingRate")) + " ", color::RED);
			_ui.insertText("}");

			if (set1.getSetting<bool>("isCalcV3"))
			{
				_ui.insertNewLine();
				_ui.insertSpan("V3评分: ");
				_ui.insertText(std::to_string(uma1.pushIntEpt("v3")), color::YELLOW);
			}
			if (set1.getSetting<bool>("isCalcV4"))
			{
				_ui.insertNewLine();
				_ui.insertSpan("V4友情训练评分: ");
				_ui.insertText(std::to_string(uma1.pushIntEpt("v4main")), color::GREEN);
				_ui.insertSpan("V4逛街训练评分: ");
				_ui.insertText(std::to_string(uma1.pushIntEpt("v4fold")), color::BLUE);
				_ui.insertSpan("V4SP评分: ");
				_ui.insertText(std::to_string(uma1.pushIntEpt("v4sp")), color::PINK);
			}
			if (set1.getSetting<bool>("isCalcV5"))
			{
				switch (uma1.pushType())
				{
				case 0:
					v5recMain = set1.getSetting<std::vector<int>>("v5DefaultSpeed")[0];
					v5recFold = set1.getSetting<std::vector<int>>("v5DefaultSpeed")[1];
					v5recSP = set1.getSetting<std::vector<int>>("v5DefaultSpeed")[2];
					break;
				case 1:
					v5recMain = set1.getSetting<std::vector<int>>("v5DefaultStamina")[0];
					v5recFold = set1.getSetting<std::vector<int>>("v5DefaultStamina")[1];
					v5recSP = set1.getSetting<std::vector<int>>("v5DefaultStamina")[2];
					break;
				case 2:
					v5recMain = set1.getSetting<std::vector<int>>("v5DefaultPower")[0];
					v5recFold = set1.getSetting<std::vector<int>>("v5DefaultPower")[1];
					v5recSP = set1.getSetting<std::vector<int>>("v5DefaultPower")[2];
					break;
				case 3:
					v5recMain = set1.getSetting<std::vector<int>>("v5DefaultGuts")[0];
					v5recFold = set1.getSetting<std::vector<int>>("v5DefaultGuts")[1];
					v5recSP = set1.getSetting<std::vector<int>>("v5DefaultGuts")[2];
					break;
				case 4:
					v5recMain = set1.getSetting<std::vector<int>>("v5DefaultWit")[0];
					v5recFold = set1.getSetting<std::vector<int>>("v5DefaultWit")[1];
					v5recSP = set1.getSetting<std::vector<int>>("v5DefaultWit")[2];
					break;
				default:
					break;
				}
				_ui.insertNewLine();
				_ui.insertText("V5期望评分: { " + std::to_string(v5ex.v5main - v5recMain) + "(主) " + std::to_string(v5ex.v5fold - v5recFold) + "(副) " + std::to_string(v5ex.v5sp - v5recSP) + "(SP) }");
				_ui.insertText("V5最高评分: { " + std::to_string(v5highest.v5main - v5recMain) + "(主) " + std::to_string(v5highest.v5fold - v5recFold) + "(副) " + std::to_string(v5highest.v5sp - v5recSP) + "(SP) }");
				_ui.insertText("V5最低评分: { " + std::to_string(v5lowest.v5main - v5recMain) + "(主) " + std::to_string(v5lowest.v5fold - v5recFold) + "(副) " + std::to_string(v5lowest.v5sp - v5recSP) + "(SP) }");
			}

			_ui.insertNewLine();
			_ui.insertOption("修改支援卡名称", 1);
			_ui.insertOption("修改属性", 2);
			_ui.insertOption("重新评估", 3);
			_ui.insertOption("保存预设", 4);
			_ui.insertOption("转到支援卡对比", 5);

			_ui.insertNewLine();
			_ui.insertOption("回到开始界面", 6);

			_ui.insertNewLine();
			_ui.insertOption("退出程序", 0);

			_ui.insertNewLine();
			_ui.insertInput();
		}
		short handlePageInput(const std::string& input) override
		{
			if (input == "1")
			{
				_ui.display("请输入新的支援卡名称: ", false);
				std::string name = _ui.getUserInput();
				uma1.getName(name);
				return page::RESULT;
			}
			else if (input == "2")
			{
				return page::EVALUATE;
			}
			else if (input == "3")
			{
				return page::CALCULATE_MAIN;
			}
			else if (input == "4")
			{
				//保存
				umaSCE_main::umaSCE_tools::Resources::Resocers res;
				res.write(uma1);
				return page::CURRENT;
			}
			else if (input == "5")
			{
				compareUma.push_back(uma1);
				return page::COMPARE;
			}
			else if (input == "6")
			{
				return page::START;
			}
			else if (input == "0")
			{
				return page::EXIT;
			}
			else
			{
				return page::CURRENT;
			}
		}
	};
} 