package cn.oraclestar.tools.sce.Res;

import java.io.FileWriter;
import java.io.IOException;
import org.json.JSONObject;
import cn.oraclestar.tools.sce.global.FileChooserUI;
import cn.oraclestar.tools.sce.global.getvar;

public class write {
    /**
    * 写出文件
    * @return 保存是否成功
    */
    private static Boolean writeout(){
        String tempjson = getvar.Res_Write_getvar();
        if (tempjson == null || tempjson.equals("")){
            return false;
        };
        JSONObject jsonobj = new JSONObject(tempjson);
        try(FileWriter file = new FileWriter(FileChooserUI.chooseDirectory(null, null)+jsonobj.getString("cardName")+".umaSCE_Data")) {
            file.write(jsonobj.toString());
            return true;
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
    };
    public write(){writeout();};
}
