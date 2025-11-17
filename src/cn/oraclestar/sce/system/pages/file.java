package cn.oraclestar.sce.system.pages;

public class file extends cn.oraclestar.sce.system.router.core {
    @Override
    protected void buildPage()
    {
        try{
            _ui.insertTitle("(设置) 文件");
            _ui.insertOptionWithoutNewLine("自动保存支援卡 { ", (short)1);
            if ((Boolean) cn.oraclestar.sce.system.resManager.core.getVaule("isAutoSaveCardData"))
            {
                _ui.insertText("开 }");
                _ui.insertHint("评估结束后立即保存支援卡文件",cn.oraclestar.sce.system.UI.Color.GRAY);
            }
            else
            {
                _ui.insertText("关 }");
            }
            
            _ui.insertNewLine();
            _ui.insertOption("支援卡默认保存路径", (short)2);
            _ui.insertHint("影响自动保存时的路径", cn.oraclestar.sce.system.UI.Color.GRAY);
            _ui.insertText("{ " + (String)(cn.oraclestar.sce.system.resManager.core.getVaule("cardDataSavePath")) + " }");
            
            //_ui.insertNewLine();
            //_ui.insertOption("支援卡默认打开路径", 3);
            //_ui.insertHint("影响打开支援卡时的路径", cn.oraclestar.sce.system.UI.Color.GRAY);
            //_ui.insertText("{ " + ws2s(set1.getSetting<wstring>("cardDataOpenPath")) + " }");
            
            _ui.insertNewLine();
            _ui.insertOption("配置文件导出路径", (short)3);
            _ui.insertHint("影响导出配置文件时的路径", cn.oraclestar.sce.system.UI.Color.GRAY);
            _ui.insertText("{ " + (String) cn.oraclestar.sce.system.resManager.core.getVaule("settingDataSavePath") + " }");
            
            _ui.insertNewLine();
            _ui.insertOption("返回", (short)0);
            
            _ui.insertNewLine();
            _ui.insertInput();
        } catch (Exception e){
            e.printStackTrace();
        }
    }
    @Override
    protected short handlePageInput(String input)
    {
        try{
            if (input.equals("1"))
            {
                cn.oraclestar.sce.system.resManager.core.toggleSetting("isAutoSaveCardData");
            }
            else if (input.equals("2"))
            {
                cn.oraclestar.sce.system.resManager.core.changeVaule("cardDataSavePath",cn.oraclestar.sce.system.tools.gui.selectorD());
            }
            //else if (input.equals("3"))
            //{
            //	set1.setSetting<std::wstring>("cardDataOpenPath", selectFolder());
            //}
            else if (input.equals("3"))
            {
                cn.oraclestar.sce.system.resManager.core.changeVaule("settingDataSavePath", cn.oraclestar.sce.system.tools.gui.selectorD());
            }
            else if (input.equals("0"))
            {
                return cn.oraclestar.sce.system.router.pages.SETTING;
            }
            return cn.oraclestar.sce.system.router.pages.CURRENT;
        } catch (Exception e){
            e.printStackTrace();
        }
        return cn.oraclestar.sce.system.router.pages.CURRENT;
    }
}
