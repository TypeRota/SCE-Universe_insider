package cn.oraclestar.sce.system.pages;

import cn.oraclestar.sce.system.global;
import cn.oraclestar.sce.system.UI.Color;
import cn.oraclestar.sce.system.router.router_core;
import cn.oraclestar.sce.system.setManager.setManager;
import cn.oraclestar.sce.system.tools.Json;
import cn.oraclestar.sce.system.umaCore.umaCore_core;

/*
################################################
#                                              #
#        Another:Lat-SKY                       #
#        Mofity by xingguangcuican6666         #
#        Date:2025-12-01                       #
#        Copyright 2025-2026 OracleLoadStar    #
#                                              #
################################################
*/

public class v5rectify extends router_core {
    private int rectifyNum = 100000;
    @Override
    protected void buildPage()
    {
        try{
            _ui.insertTitle("(V5) 校正");
            if((boolean)setManager.getVaule("isV5rectify")){  
                _ui.insertHint("当前状态: { 已校正 }", Color.GREEN);
            } else {
                _ui.insertHint("当前状态: { 未校正 }", Color.RED);
            }
            _ui.insertNewLine();
            _ui.insertOption("速度", (short)100);
            _ui.insertText("{ " + Json.toMap((String)setManager.getVaule("v5DefaultSpeed")).get("main").toString() + "(主) " +
            Json.toMap((String)setManager.getVaule("v5DefaultSpeed")).get("sub").toString() + "(副) " +
            Json.toMap((String)setManager.getVaule("v5DefaultSpeed")).get("SP").toString() + "(SP) }");
            
            _ui.insertNewLine();
            _ui.insertOption("耐力", (short)101);
            _ui.insertText("{ " + Json.toMap((String)setManager.getVaule("v5DefaultStamina")).get("main").toString() + "(主) " +
            Json.toMap((String)setManager.getVaule("v5DefaultStamina")).get("sub").toString() + "(副) " +
            Json.toMap((String)setManager.getVaule("v5DefaultStamina")).get("SP").toString() + "(SP) }");
            
            _ui.insertNewLine();
            _ui.insertOption("力量", (short)102);
            _ui.insertText("{ " + Json.toMap((String)setManager.getVaule("v5DefaultPower")).get("main").toString() + "(主) " +
            Json.toMap((String)setManager.getVaule("v5DefaultPower")).get("sub").toString() + "(副) " +
            Json.toMap((String)setManager.getVaule("v5DefaultPower")).get("SP").toString() + "(SP) }");
            
            _ui.insertNewLine();
            _ui.insertOption("根性", (short)103);
            _ui.insertText("{ " + Json.toMap((String)setManager.getVaule("v5DefaultGuts")).get("main").toString() + "(主) " +
            Json.toMap((String)setManager.getVaule("v5DefaultGuts")).get("sub").toString() + "(副) " +
            Json.toMap((String)setManager.getVaule("v5DefaultGuts")).get("SP").toString() + "(SP) }");
            
            _ui.insertNewLine();
            _ui.insertOption("智力", (short)104);
            _ui.insertText("{ " + Json.toMap((String)setManager.getVaule("v5DefaultWit")).get("main").toString() + "(主) " +
            Json.toMap((String)setManager.getVaule("v5DefaultWit")).get("sub").toString() + "(副) " +
            Json.toMap((String)setManager.getVaule("v5DefaultWit")).get("SP").toString() + "(SP) }");
            
            _ui.insertNewLine();
            _ui.insertOption("校正全部", (short)1);
            _ui.insertOptionWithoutNewLine("校正次数 : { ", (short)2);
            _ui.insertText(String.valueOf(rectifyNum) + " }");
            
            _ui.insertNewLine();
            _ui.insertOption("返回", (short)0);
            
            _ui.insertInput();
        } catch (Exception e){
            e.printStackTrace();
            System.exit(0);
        }
    }
    @Override
    protected short handlePageInput(String input)
    {
        umaCore_core uma0 = global.uma0;

        uma0.destory();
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
}
