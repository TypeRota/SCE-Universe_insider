package cn.oraclestar.sce.system.UI.fmt;

public class fmt {
    @Deprecated
    public static void print(String Controllor,String format,String text){
        System.out.println(Controllor + text);
        System.out.println("\033[0m");
    };

    @Deprecated
    public static String fg(rgb color){
        return "\033[38;2;"+String.valueOf(color.R)+";"+String.valueOf(color.G)+";"+String.valueOf(color.B)+"m";   
    }
    
    @Deprecated
    public static String bg(rgb color){
        return "\033[48;2;"+String.valueOf(color.R)+";"+String.valueOf(color.G)+";"+String.valueOf(color.B)+"m";   
    }
}
