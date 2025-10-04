package cn.oraclestar.tools.sce.global;

public class getvar {
    public static native String Res_Read_getvar();
    public static native String Res_Write_getvar();
    public static native String Settings_Read_getvar();
    public static native String Settings_Write_getvar();
    static{
        System.loadLibrary("getvar");
    }

}
