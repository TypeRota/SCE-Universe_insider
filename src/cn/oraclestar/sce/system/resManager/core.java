package cn.oraclestar.sce.system.resManager;

public class core extends setManager {
    //init
    volatile static core rescore = null;

    public static cn.oraclestar.sce.system.resManager.core getCore() throws Exception{
        if(rescore != null){
            return rescore;
        }
        synchronized(cn.oraclestar.sce.system.resManager.core.class){
            if(rescore == null){
                rescore = new core();
            }
        }
        return rescore;
    }

    private core() throws Exception{
        super();
    }    
}
