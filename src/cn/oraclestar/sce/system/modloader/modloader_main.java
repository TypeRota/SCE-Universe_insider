package cn.oraclestar.sce.system.modloader;

public interface modloader_main {
    final String pluginName = "";
    final String version = "";
    void onEnable();
    void onDisable();
    void innerToPage(cn.oraclestar.sce.system.UI.UI_core ui_core,short now_page);
    short innerHandle(String Input,short now_page);
}
