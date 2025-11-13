package cn.oraclestar.sce.system.UI;

public class rgb extends color_ {
    private final String ansi;
    public rgb(int R,int G,int B){
        super();
        this.ansi = ANIS2RGB(R,G,B);
    }
    @Override
    public String toString(){
        return ansi;
    }
}
