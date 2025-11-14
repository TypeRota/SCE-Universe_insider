package cn.oraclestar.sce.system.resManager;

import java.util.HashMap;
import java.util.Map;

public interface setStore_ {
    public static Map<String,Boolean> setStore = new HashMap<String,Boolean>();
    public static Map<String,Boolean> setStoreC = new HashMap<String,Boolean>();
    public void putSetting(String key,Boolean vaule);
    public boolean getSetting(String key);
}
