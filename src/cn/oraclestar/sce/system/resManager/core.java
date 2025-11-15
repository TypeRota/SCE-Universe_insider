package cn.oraclestar.sce.system.resManager;

import java.util.HashMap;
import java.util.Map;

public class core extends setManager {
    //init
    volatile static core rescore = null;

    public static cn.oraclestar.sce.system.resManager.core getCore(){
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

    public core(){
        super();
        Map<String,String> temp_StringMap = new HashMap<>();
        temp_StringMap.put("homeTitle","SCE-UNIVERSE");
        cn.oraclestar.sce.system.resManager.setManager.inputSet(cn.oraclestar.sce.system.resManager.type.string,temp_StringMap);
    }    
}
