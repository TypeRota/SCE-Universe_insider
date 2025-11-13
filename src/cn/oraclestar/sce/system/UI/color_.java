package cn.oraclestar.sce.system.UI;

public class color_ {
    protected static String ANIS2RGB(int R,int G,int B){
        return "\033[38;2;"+String.valueOf(R)+";"+String.valueOf(G)+";"+String.valueOf(B)+"m";
    }
}
