package cn.oraclestar.sce.system.setManager;

/*
################################################
#                                              #
#        Another:xingguangcuican6666           #
#        Date:2025-11-24                       #
#        Copyright 2025-2026 OracleLoadStar    #
#                                              #
################################################
*/

public class core extends setManager {
    //init
    volatile static core rescore = null;

    public static cn.oraclestar.sce.system.setManager.core getCore() throws Exception{
        if(rescore != null){
            return rescore;
        }
        synchronized(cn.oraclestar.sce.system.setManager.core.class){
            if(rescore == null){
                rescore = new core();
            }
        }
        return rescore;
    }

    private core() throws Exception{
        super();
    };
}
