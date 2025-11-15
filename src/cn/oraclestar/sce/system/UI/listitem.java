package cn.oraclestar.sce.system.UI;
 
import cn.oraclestar.sce.system.UI.fmt.rgb;
 
public class listitem {
    public String textContent = "";
    public rgb color = Color.DEFAULT;
    public listitem(String textContent, rgb color){
        this.textContent = textContent;
        this.color = color;
    }
}
