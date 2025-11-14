package cn.oraclestar.sce.system.pages;

import cn.oraclestar.sce.system.UI.Color;
import cn.oraclestar.sce.system.UI.UI;

abstract public class pageheader {
    protected static UI _ui = new UI();
    // @Deprecated
    // abstract void buildPage();
    protected String displayEditInfo(String editContent, short oldValue){
        _ui.display("您正在修改: " + editContent, true);
        _ui.display("当前值: " + String.valueOf(oldValue), true);
        _ui.display("# ", false, Color.YELLOW);
        return _ui.getUserInput();
    }
    protected String displayEditInfo(String editContent, int oldValue)
    {
        _ui.display("您正在修改: " + editContent, true);
        _ui.display("当前值: " + String.valueOf(oldValue), true);
        _ui.display("# ", false, Color.YELLOW);
        return _ui.getUserInput();
    }
    protected String displayEditInfo(String editContent, String oldValue)
    {
        _ui.display("您正在修改: " + editContent, true);
        _ui.display("当前值: " + oldValue, true);
        _ui.display("# ", false, Color.YELLOW);
        return _ui.getUserInput();
    }
    
}
