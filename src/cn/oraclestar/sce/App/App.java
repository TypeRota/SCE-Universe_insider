package cn.oraclestar.sce.App;

public class App {
    public static void main(String[] args) throws Exception {
        cn.oraclestar.sce.system.tools.gui a = new cn.oraclestar.sce.system.tools.gui();
        java.io.File b  = a.selector();
        cn.oraclestar.sce.system.router.core router = new cn.oraclestar.sce.system.router.core();
        router.addPage(cn.oraclestar.sce.system.router.pages.WELCOME,new cn.oraclestar.sce.system.pages.welcome());
        router.setInitialPage(cn.oraclestar.sce.system.router.pages.WELCOME);
        router.start();
    }
}
