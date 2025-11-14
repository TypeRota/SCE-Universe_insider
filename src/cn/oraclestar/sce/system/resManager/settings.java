package cn.oraclestar.sce.system.resManager;

import java.util.ArrayList;
import java.util.Map;

import org.w3c.dom.css.RGBColor;

public class settings implements setStore_ {
    
    volatile private static settings set1 = null;
    
    // private Map<String,Boolean> set_ = new HashMap<String,Boolean>();
    public void putSetting(String key,Boolean vaule){
        setStore_.setStore.put(key,vaule);
    }

    public boolean getSetting(String key){
        return setStore_.setStore.get(key);
    }

    private ArrayList<String> key = new ArrayList<String>();

    // private ArrayList<Boolean> vaule = new ArrayList<Boolean>();

    private void build_setStore(Map<String,Boolean> store){
        if(!(store instanceof Map<String,Boolean>))return;
        key.add("isShowFriendshipRate");
        key.add("isShowAllFriendshipRate");
        key.add("isShowNonSpecialtyRate");
        key.add("isShowAllNonSpecialtyRate");
        key.add("isShowSpecialtySpRate");
        key.add("isShowNonSpecialtySpRate");
        key.add("isShowTrueSpecialtyRate");
        for(String temp : key){
            store.put(temp,false);
        }
    };

    private settings(){
        build_setStore(setStore_.setStore);
        build_setStore(setStore_.setStoreC);
    };
    
    public static settings getInstance(){
        if(set1 != null){
            return set1;
        };
        synchronized(settings.class){
            if(set1 == null){
                set1 = new settings();
                return set1;
            }
        }
        return set1;
    };

}
