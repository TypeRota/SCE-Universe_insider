package cn.oraclestar.sce.system.pages;

public class develop extends cn.oraclestar.sce.system.router.core {
    @Override	
    protected void buildPage() 
    {
        try
        {
            _ui.insertTitle("(设置) 开发者");
            _ui.insertOptionWithoutNewLine("WebUI端口 { ",(short)1);
            _ui.insertSpan(String.valueOf((Integer)cn.oraclestar.sce.system.resManager.core.getVaule("port")));
            _ui.insertText(" }");
            
            _ui.insertNewLine();
            _ui.insertInput();
        }
        catch (Exception e){
            e.printStackTrace();
        }
    }
    @Override
    protected short handlePageInput(String input)
    {
        try{
            if (input.equals("1"))
            {
                cn.oraclestar.sce.system.resManager.core.changeVaule("port", toNum(displayEditInfo("WebUI端口", String.valueOf((Integer)(cn.oraclestar.sce.system.resManager.core.getVaule("port"))))));
            }
            return cn.oraclestar.sce.system.router.pages.CURRENT;
        } catch (Exception e){
            //TODO Fix the bug 
            e.printStackTrace();
        }
        return cn.oraclestar.sce.system.router.pages.CURRENT;
    }
    
}
