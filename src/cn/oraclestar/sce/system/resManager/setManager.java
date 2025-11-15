package cn.oraclestar.sce.system.resManager;

import java.util.List;
import java.util.Map;

public class setManager implements list_Boolen_Map,list_Int_Map,list_String_Map {
    public static void inputSet(int type,Map<String,?> tempMap){
        if(type == cn.oraclestar.sce.system.resManager.type.string){
            cn.oraclestar.sce.system.resManager.list_String_Map.temp_maps.add((Map<String,String>)tempMap);
        } else if(type == cn.oraclestar.sce.system.resManager.type.Int){
            cn.oraclestar.sce.system.resManager.list_Int_Map.temp_maps.add((Map<String,Integer>)tempMap);
        } else if (type == cn.oraclestar.sce.system.resManager.type.bool){
            cn.oraclestar.sce.system.resManager.list_Boolen_Map.temp_maps.add((Map<String,Boolean>)tempMap);
        }
    }
    public static String getStringSet(String key) throws Exception{
        for(Map<String,String> map : cn.oraclestar.sce.system.resManager.list_String_Map.temp_maps){
            if(map == null)continue;
            for (Map.Entry<String,String> e : map.entrySet()){
                if(e.getKey().toString().equals(key)){
                    return e.getValue();
                }
            };
        }
        throw(new Exception("set.setManager: Undefine Setting"));
    }
    public static int getIntSet(String key) throws Exception{
        for(Map<String,Integer> map : cn.oraclestar.sce.system.resManager.list_Int_Map.temp_maps){
            if(map == null)continue;
            for (Map.Entry<String,Integer> e : map.entrySet()){
                if(e.getKey().toString().equals(key)){
                    return e.getValue();
                }
            }
        }
        throw(new Exception("set.setManager: Undefine Setting"));
    }
    public static Boolean getBoolSet(String key) throws Exception{
        for(Map<String,Boolean> map : cn.oraclestar.sce.system.resManager.list_Boolen_Map.temp_maps){
            if(map == null)continue;
            for (Map.Entry<String,Boolean> e : map.entrySet()){
                if(e.getKey().toString().equals(key)){
                    return e.getValue();
                }
            }
        }
        throw(new Exception("set.setManager: Undefine Setting"));
    }

}
