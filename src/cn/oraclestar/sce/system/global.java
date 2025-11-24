package cn.oraclestar.sce.system;

import cn.oraclestar.sce.system.umaCore.umaCore_core;

public class global {
    volatile private static global core = null;
    private global() throws Exception{
        // 获取设置实例
        cn.oraclestar.sce.system.setManager.setManager_core.getCore();
        umaCore_core uma1 = new umaCore_core();
    }
    public static global getcore(){
        if(core !=null) return core;
        synchronized(global.class){
            if(core == null){
                try {
                    core = new global();
                    return core;
                }catch(Exception e){
                    e.printStackTrace();
                }
            }
        }
        return core;
    }
}
